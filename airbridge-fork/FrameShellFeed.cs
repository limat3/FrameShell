using System;
using System.IO;
using System.Linq;
using System.Text.Encodings.Web;
using System.Text.Json;
using System.Text.Json.Nodes;
using System.Threading;
using System.Windows;
using AirBridge.Net;

namespace AirBridge.Phone
{
    /// <summary>
    /// FRAMESHELL FORK. Keeps %LOCALAPPDATA%\AirBridge\frameshell.json current for the FrameShell bar: connected devices and
    /// their batteries, the call in progress, the latest phone notifications and the file transfers. Read-only for the
    /// reader, written atomically, and it changes nothing on the wire, so the stock Android APK works as before.
    /// Unlike widgets.json this is written by every build, not only the signed installer.
    /// </summary>
    public static class FrameShellFeed
    {
        private static Timer? _debounce, _tick;
        private static string _last = "";
        private static PeerService? _peers;

        public static string DataPath => Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData), "AirBridge", "frameshell.json");

        public static void Start(PeerService peers)
        {
            _peers = peers;
            _debounce = new Timer(_ => Build(), null, Timeout.Infinite, Timeout.Infinite);
            _tick = new Timer(_ => Build(), null, TimeSpan.FromSeconds(2), TimeSpan.FromSeconds(5));  // the PC's own battery and the clock-based "age" move on their own
            DeviceBatteryStore.Changed += Soon;
            PhoneNotifHub.Changed += Soon;
            peers.StateChanged += Soon;
            peers.TransfersChanged += Soon;
        }

        private static void Soon() => _debounce?.Change(300, Timeout.Infinite);

        // The stores are filled on the UI thread, so the snapshot is taken there too.
        private static void Build()
        {
            var d = Application.Current?.Dispatcher;
            if (d == null) return;
            d.BeginInvoke(new Action(Write));
        }

        private static void Write()
        {
            try
            {
                var devices = new JsonArray();
                foreach (var p in PeerBus.Peers())
                {
                    var b = DeviceBatteryStore.Get(p.Id);
                    var o = new JsonObject { ["name"] = p.Name, ["platform"] = p.Platform };
                    if (b is BatteryLevel l) { o["pct"] = l.Pct; o["charging"] = l.Charging; }
                    devices.Add(o);
                }
                var pc = PcBatterySharer.Read();

                var calls = new JsonArray();
                foreach (var c in PhoneNotifHub.ActiveCalls)
                    calls.Add(new JsonObject
                    {
                        ["phone"] = PhoneNotifHub.PhoneName(c.PhoneId),
                        ["state"] = c.State.ToString().ToLowerInvariant(),
                        ["who"] = c.Caller,
                        ["since"] = c.Since?.ToUnixTimeSeconds() ?? 0,
                    });

                var notifs = new JsonArray();
                foreach (var n in PhoneNotifHub.Store.Items.Values.Where(x => !x.IsStatus).OrderByDescending(x => x.Ts).Take(8))
                    notifs.Add(new JsonObject
                    {
                        ["phone"] = PhoneNotifHub.PhoneName(n.PhoneId),
                        ["app"] = n.App,
                        ["title"] = n.Headline,
                        ["text"] = n.Body,
                        ["t"] = n.Ts.ToUnixTimeSeconds(),
                        ["id"] = n.Id,
                    });

                var transfers = new JsonArray();
                foreach (var t in (_peers?.Transfers.Snapshot() ?? Array.Empty<TransferView>()).Take(6))
                    transfers.Add(new JsonObject
                    {
                        ["peer"] = t.PeerName,
                        ["label"] = t.Label,
                        ["in"] = t.Incoming,
                        ["pct"] = (int)Math.Round(t.Fraction * 100),
                        ["state"] = t.State.ToString().ToLowerInvariant(),
                        ["waiting"] = t.Waiting,
                        ["bps"] = (long)t.BytesPerSec,
                    });

                var root = new JsonObject
                {
                    ["v"] = 1,
                    ["ts"] = DateTimeOffset.UtcNow.ToUnixTimeSeconds(),  // changes every write, so a reader can tell AirBridge is alive
                    ["devices"] = devices,
                    ["calls"] = calls,
                    ["notifs"] = notifs,
                    ["transfers"] = transfers,
                };
                if (pc is BatteryLevel own) root["pc"] = new JsonObject { ["pct"] = own.Pct, ["charging"] = own.Charging };
                string json = root.ToJsonString(new JsonSerializerOptions { Encoder = JavaScriptEncoder.UnsafeRelaxedJsonEscaping });
                if (json == _last) return;
                _last = json;
                Directory.CreateDirectory(Path.GetDirectoryName(DataPath)!);
                string tmp = DataPath + ".tmp";
                File.WriteAllText(tmp, json);
                File.Move(tmp, DataPath, overwrite: true);
            }
            catch (Exception ex) { Log.Warn($"FrameShell feed: {ex.Message}"); }
        }
    }
}
