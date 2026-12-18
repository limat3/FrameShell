# Quick Share / Nearby Connections BANDWIDTH UPGRADE (BWU), seen from a native C++ Windows RECEIVER

Sources read (shallow blobless clone of github.com/google/nearby @ 57697f6, nothing executed), under
`...\scratchpad\qs2\nearby\`:
`connections/implementation/{bwu_manager.cc, base_bwu_handler.cc, base_pcp_handler.cc, offline_frames.cc,
offline_frames_validator.cc, endpoint_channel_manager.cc, base_endpoint_channel.cc, endpoint_manager.cc,
proto/offline_wire_formats.proto, mediums/wifi_hotspot/*, mediums/wifi_direct/*, flags/*}`,
`connections/strategy.cc`, `internal/platform/implementation/windows/{wifi_direct_medium.cc, wifi_hotspot_medium.cc,
wifi_hotspot_native.cc}`. Also NearDrop `PROTOCOL.md` (one paragraph) and rquickshare `inbound.rs` (no BWU handling at all).
Local: `airbridge/AirBridge/Net/Link/WfdLegacyHost.cs`, `quickshare/qs_test.cpp`.

Legend: "V" = read in the source above. UNVERIFIED = not in the OSS tree (the phone runs Google Play services, which is
CLOSED source and may differ from this open repo; every statement about what the *phone* does is therefore at best
"what the OSS reference does").

Wire basics (V): all protobuf is proto2; encode like NOTES.md sec 5. Every BWU frame is an `OfflineFrame` carried exactly
like any other (plain before keys, SecureMessage after; on the OLD TCP channel for the control frames).
Tag math used below: tag = (field<<3)|wiretype (0 varint, 2 length-delimited).

---------------------------------------------------------------------------------------------------------------------
## 1. What frame type 12 is, and what to reply

V1Frame.FrameType (V, proto line 39-53): 1 CONNECTION_REQUEST, 2 CONNECTION_RESPONSE, 3 PAYLOAD_TRANSFER,
**4 BANDWIDTH_UPGRADE_NEGOTIATION**, 5 KEEP_ALIVE, 6 DISCONNECTION, 7 PAIRED_KEY_ENCRYPTION, 8 AUTHENTICATION_MESSAGE,
9 AUTHENTICATION_RESULT, 10 AUTO_RESUME, 11 AUTO_RECONNECT, **12 BANDWIDTH_UPGRADE_RETRY**.
(NOTES.md sec 5 lists only 1-7; the BWU frame is V1Frame field 5, keep_alive 6, disconnection 7.)

V1Frame fields (V): type(1) connection_request(2) connection_response(3) payload_transfer(4)
bandwidth_upgrade_negotiation(5) keep_alive(6) disconnection(7) paired_key_encryption(8) authentication_message(9)
authentication_result(10) auto_resume(11) auto_reconnect(12) **bandwidth_upgrade_retry(13)**.

    message BandwidthUpgradeRetryFrame {            // tag of V1Frame field 13 = 0x6A
      repeated Medium supported_medium = 1;         // 08 <enum>  (unpacked varints; accept packed too)
      optional bool   is_request       = 2;         // 10 01
    }
    enum Medium: 2 BLUETOOTH, 3 WIFI_HOTSPOT, 4 BLE, 5 WIFI_LAN, 6 WIFI_AWARE, 7 NFC, 8 WIFI_DIRECT, 9 WEB_RTC,
                 10 BLE_L2CAP, 11 USB, 12 WEB_RTC_NON_CELLULAR, 13 AWDL, 14 WIFI_AWARE_R4

Proto comments (V): supported_medium = "mediums this device supports upgrading to, filtered by strategy and the device's
limitations"; is_request = "If true, expect the remote endpoint to send back the latest supported_medium".

The phone's list `5,8,3,9,10,2,4,7` = WIFI_LAN, WIFI_DIRECT, WIFI_HOTSPOT, WEB_RTC, BLE_L2CAP, BLUETOOTH, BLE, NFC is exactly
the priority order produced by `P2pPointToPointPcpHandler::GetConnectionMediumsByPriority` (V: AWDL, WIFI_LAN, WIFI_AWARE_R4,
WIFI_DIRECT (only if Wi-Fi + GC available), WIFI_HOTSPOT (client available), WEB_RTC, BLUETOOTH, BLE). So type 12 is the phone
saying "these are the mediums I can upgrade to, best first". P2P_POINT_TO_POINT is the Quick Share strategy.

**The OSS tree has NO sender and NO handler for type 12** (grep of all connections/ sources: only the proto defines it; the
only "retry" in BwuManager is an internal timer, `RetryUpgradesAfterDelay`, 5 s then 10 s). So the exact semantics are
UNVERIFIED. Best reading: it is a mediums-exchange / "please (re)start an upgrade" nudge from the phone to the ADVERTISER.

Correct reply (best evidence, in order):
 a. If `is_request` is set (field 2 == 1), reply with your own type-12 frame, `is_request` absent/false, listing only
    what you will really do (see sec 4). qs_test.cpp already does a version of this with `5,8,3`.
 b. The reply alone achieves nothing in the reference; the actual upgrade is driven by BANDWIDTH_UPGRADE_NEGOTIATION.
    The advertiser must send UPGRADE_PATH_AVAILABLE itself (sec 2). NearDrop PROTOCOL.md says the same: "After the transfer is
    accepted, the server may ask the client for a bandwidth upgrade by sending a corresponding packet with its chosen
    medium and authentication credentials".
 c. Our ConnectionResponse does NOT carry a medium list (V: ConnectionResponseFrame has no mediums field). Capability is
    never signalled there. Fields it can carry (V): status(1, deprecated int32), handshake_data(2), response(3: ACCEPT=1),
    os_info(4){type(1)}, multiplex_socket_bitmask(5, send 0), nearby_connections_version(6, deprecated),
    safe_to_disconnect_version(7; OSS flag default 0, value Google sends UNVERIFIED), location_hint(8),
    keep_alive_timeout_millis(9), **wifi_direct_device_name(10)** (the sender's Wi-Fi Direct device name: the OSS
    `ForConnectionResponse(status, os_info, device_name)` always sets it; OSS Windows uses the uppercased computer name).
    Cheap, harmless addition for WFD experiments: field 10 = our computer name, tag `52 <len> <bytes>`.
    Existing NOTES.md hex stays valid; mediums/roles come from other places:
      - the phone's ConnectionRequest: `mediums`(5), `medium_metadata`(7) -> see below. LOG ALL OF IT, we currently ignore it.
      - our own UPGRADE_PATH_REQUEST (sec 2.4) carries our roles when we want the phone to host.

ConnectionRequestFrame.medium_metadata (field 7) = MediumMetadata (V): supports_5_ghz(1,bool) bssid(2,str) ip_address(3,bytes)
supports_6_ghz(4) mobile_radio(5) ap_frequency(6,int32 MHz, -1 none, -2 ethernet) available_channels(7){channels packed}
wifi_direct_cli_usable_channels(8) wifi_lan_usable_channels(9) wifi_aware_usable_channels(10)
wifi_hotspot_sta_usable_channels(11) **medium_role(12)** **supported_wifi_direct_auth_types(13, packed enum)**.
MediumRole(V): support_wifi_direct_group_owner(1) support_wifi_direct_group_client(2) support_wifi_hotspot_host(3)
support_wifi_hotspot_client(4) support_wifi_aware_publisher(5) support_wifi_aware_subscriber(6) support_awdl_publisher(7)
support_awdl_subscriber(8). WifiDirectAuthType: 1 WITH_PASSWORD (ssid/passphrase; comment: "Android supports this type, but
Windows does not"), 2 WITH_PIN (deprecated), 3 WITH_DEVICE_NAME ("Android and Windows both support").
`medium_role` is only sent when the (default-OFF in OSS) flag kEnableDynamicRoleSwitch is on; it is the key to knowing whether
the phone will host a GO/hotspot.

### Who initiates (V)
`BasePcpHandler` after the connection is accepted by both sides (`OnConnectionAccepted` path, base_pcp_handler.cc:2606):
`if (pending_connection_info.is_incoming && client->AutoUpgradeBandwidth()) bwu_manager_->InitiateBwuForEndpoint(...)`.
`is_incoming` = the ADVERTISER (the side that was connected to) = the Quick Share RECEIVER = us. The "initiator" is the one
that HOSTS the new medium and sends UPGRADE_PATH_AVAILABLE; the discoverer (phone/sender) is the "client" that connects.
Independent of who sends the file. There is also a manual API (`InitiateBandwidthUpgrade`, offline_service_controller.cc:170)
that either side's app can call; whether Google's Quick Share calls it on the sender after ACCEPT is UNVERIFIED
(closed source), but would explain why the phone does nothing by itself.
Dynamic role switch (flag, off by default in OSS; UNVERIFIED on the phone): if the initiator cannot host but the peer can,
`NeedToSwitchRole` makes the advertiser send UPGRADE_PATH_REQUEST (event 7), and the PEER (phone) then becomes the initiator
and hosts. Google's own Windows client relies on exactly this for Wi-Fi Direct (V: wifi_direct_medium.cc header comment).

Frames of type 4/12 before both sides confirmed the connection are rejected/filtered (V: `OnBwuNegotiationFrame` "skips ...
before PCP connected"; flag-gated frame filtering on unconfirmed endpoints). In our flow "confirmed" = both
CONNECTION_RESPONSE(ACCEPT) exchanged, i.e. right after our ConnectionResponse. Sending earlier than that is wrong.

---------------------------------------------------------------------------------------------------------------------
## 2. Full message sequence (V: bwu_manager.cc, offline_frames.cc)

Roles: **H** = hoster/initiator (hosts new medium, sends UPGRADE_PATH_AVAILABLE, accepts the new TCP socket).
**C** = client (receives UPGRADE_PATH_AVAILABLE, joins the medium, opens the new TCP socket). In the default flow H = our PC
(advertiser), C = phone. All control frames below ride the OLD (current, encrypted) channel unless marked NEW.

    H -> C  (old)  UPGRADE_PATH_AVAILABLE   {medium, credentials, supports_client_introduction_ack=true}
            H starts the medium + a TCP server socket (port 0 = OS picks) BEFORE sending this.
    C       joins the Wi-Fi network / group, opens TCP to the address(es) in the credentials (timeout of the attempt: UNVERIFIED).
    C -> H  (NEW, PLAINTEXT, framed)  CLIENT_INTRODUCTION {endpoint_id, [supports_disabling_encryption], [last_endpoint_id]}
    H -> C  (NEW, PLAINTEXT)           CLIENT_INTRODUCTION_ACK   (C reads it only because H set supports_client_introduction_ack;
            H waits for the introduction at most 5 s: kReadClientIntroductionFrameTimeout)
    --- from here each side runs RunUpgradeProtocol; the new channel is registered as THE channel for the endpoint, encrypted
        with the SAME crypto context (see 2.5), and its WRITES are paused until SAFE_TO_CLOSE arrives ---
    C -> H  (old, encrypted)  LAST_WRITE_TO_PRIOR_CHANNEL        (C: "no more writes from me on the old channel")
    H -> C  (old, encrypted)  LAST_WRITE_TO_PRIOR_CHANNEL        (both sides send it right after registering the new channel)
    on receiving the peer's LAST_WRITE, each side replies on the old channel:
    H -> C  (old, encrypted)  SAFE_TO_CLOSE_PRIOR_CHANNEL
    C -> H  (old, encrypted)  SAFE_TO_CLOSE_PRIOR_CHANNEL
    on receiving the peer's SAFE_TO_CLOSE each side: DisableEncryption() on the old channel, writes a PLAINTEXT
    OfflineFrame DISCONNECTION{request_safe_to_disconnect=false, ack=false}, does one Read(), closes the old TCP socket
    (reason UPGRADED), then Resume()s the new channel (unpauses writes) and keeps going (file chunks, keep-alives).
    Failure: C -> H (old) UPGRADE_FAILURE {upgrade_path_info{medium=<the one that failed>}} -> H reverts the medium, picks the
    next untried medium from the peer's list, and sends a new UPGRADE_PATH_AVAILABLE; if none and the current medium is not
    WIFI_LAN/AWDL it retries after 5 s, then 10 s steps (never, if the current medium IS WIFI_LAN: see sec 5).

### 2.1 Byte layouts (all verified from offline_frames.cc; `OF` = OfflineFrame wrapper `08 01 12 <len> <V1Frame>`)

V1Frame for BWU = `08 04` (type=4) `2A <len> <BandwidthUpgradeNegotiationFrame>`.

BandwidthUpgradeNegotiationFrame: event_type(1) `08 <n>`; upgrade_path_info(2) `12`; client_introduction(3) `1A`;
client_introduction_ack(4) `22` (never emitted by OSS); safe_to_close_prior_channel(5) `2A` (never emitted by OSS).
EventType: 1 UPGRADE_PATH_AVAILABLE, 2 LAST_WRITE_TO_PRIOR_CHANNEL, 3 SAFE_TO_CLOSE_PRIOR_CHANNEL, 4 CLIENT_INTRODUCTION,
5 UPGRADE_FAILURE, 6 CLIENT_INTRODUCTION_ACK, 7 UPGRADE_PATH_REQUEST.

Fixed frames (complete OfflineFrame bytes, before SecureMessage / length prefix):

    LAST_WRITE_TO_PRIOR_CHANNEL   08 01 12 06 08 04 2A 02 08 02
    SAFE_TO_CLOSE_PRIOR_CHANNEL   08 01 12 06 08 04 2A 02 08 03
    CLIENT_INTRODUCTION_ACK       08 01 12 06 08 04 2A 02 08 06
    DISCONNECTION (plain, old ch) 08 01 12 04 08 06 3A 00         (as NOTES.md 4.6: request/ack fields omitted = false)

CLIENT_INTRODUCTION (what the phone sends on the NEW socket, we must parse):
    BWU = 08 04 | 1A <len> { 0A <len> endpoint_id(str) | 10 <0/1> supports_disabling_encryption | 1A <len> last_endpoint_id(str) }
    endpoint_id is REQUIRED (validator rejects without). It is the PHONE's local endpoint id (4 chars), last_endpoint_id its
    id on the previous channel; use either to map to our session (we have exactly one session, just accept).
    If WE are the client (role switch case) we send endpoint_id = our 4-char id from the mDNS name.

UPGRADE_PATH_AVAILABLE, outer: BWU = `08 01 | 12 <len> UpgradePathInfo`.
UpgradePathInfo fields (V): medium(1, `08 <n>`), wifi_hotspot_credentials(2, `12`), wifi_lan_socket(3, `1A`),
bluetooth_credentials(4), wifi_aware_credentials(5), wifi_direct_credentials(6, `32`), supports_disabling_encryption(7, `38 xx`),
web_rtc_credentials(8), supports_client_introduction_ack(9, `48 01`), upgrade_path_request(10, `52`), awdl(11),
wifi_aware_r4(12). UpgradePathInfo.Medium has the same numbers as above EXCEPT 10 is reserved/absent.
OSS always sets (9)=true. Recommended: set (9)=true and OMIT (7) (see 2.5; this forces encryption).

WifiHotspotCredentials (medium=3) (V, proto 268-289): ssid(1,str) password(2,str) port(3,int32) gateway(4,str, default "0.0.0.0")
frequency(5,int32 MHz or band, default -1) address_candidates(6, repeated ServiceAddress).
ServiceAddress: ip_address(1,bytes: 4 bytes IPv4 or 16 IPv6, network order) port(2,int32).
Validator the receiver runs (V): ssid present; password present, length 8..64; need gateway or >=1 address_candidates;
if gateway non-empty it must match IPv4 regex AND port must be 1..65535; every address candidate must have 4 or 16 byte ip.
Receivers ignore gateway/port when address_candidates exist. OSS sender fills BOTH (gateway/port = last candidate = IPv4).

WifiDirectCredentials (medium=8) (V, proto 321-): ssid(1) password(2) port(3) frequency(4, REQUIRED, >= -1) gateway(5, default
"0.0.0.0") ip_v6_address(6, bytes 16) service_name(7, deprecated) pin(8) device_name(9).
Validator (V): valid iff (ssid matches `^DIRECT-[a-zA-Z0-9]{2}.*$` AND len<=32 AND password len 8..64) OR (device_name present,
len<32 AND pin present, len 0..16). frequency must be present. Android CLIENT code path is closed source; the OSS Windows
client rejects ssid/password types ("SSID/PASSWORD auth type is not supported") and requires device_name+pin.

Both credentials examples (hotspot-style, hex of the UpgradePathInfo content):
    medium=3:  08 03
    creds:     12 <len> { 0A <n>ssid | 12 <n>pw | 18 <port varint> | 22 <n>"192.168.137.1" | 28 <freq varint or FFFFFFFF0F for -1>
                          | 32 0A {0A 04 C0 A8 89 01 | 10 <port>} }
    ack-cap:   48 01
(-1 as int32 varint = FF FF FF FF FF FF FF FF FF 01, 10 bytes; for int32 protoc sign-extends to 64 bits.)

UPGRADE_FAILURE: BWU = `08 05 | 12 <len> { 08 <medium> }` (OSS echoes the received upgrade_path_info; only medium is required).

UPGRADE_PATH_REQUEST (event 7; role switch; sent by the side that CANNOT host):
    BWU = 08 07 | 12 <len> UpgradePathInfo{ 08 <proposed medium> | 52 <len> UpgradePathRequest{
            0A <n> <packed mediums, one byte each> | 12 <len> MediumMetadata{ 08 <supports_5_ghz> | 62 <len> MediumRole{...} } } }
    UpgradePathRequest: mediums(1, packed repeated Medium), medium_meta_data(2). The receiver builds `hostable_mediums` where
    CanHost(local, remote): WIFI_DIRECT needs local GO && remote GC; WIFI_HOTSPOT needs local hotspot-host && remote
    hotspot-client; then starts BWU itself with role switch disabled. If nothing hostable it answers UPGRADE_FAILURE.
    Whether the phone honours it UNVERIFIED (OSS flag kEnableDynamicRoleSwitch default false; phone build unknown).

### 2.2 Hotspot sequence specifics (V)
H (OSS Windows) starts a Wi-Fi Direct LEGACY group owner as its "hotspot": `IsAutonomousGroupOwnerEnabled(true)`,
`LegacySettings.IsEnabled(true)`, `Passphrase = 8 random hex chars`, `Ssid = "DIRECT-" + <random uint32 decimal>`, frequency = -1
unless the Intel PIE SDK reports the GO channel. Server socket port 0 -> OS picks; address_candidates come from the hotspot
adapter's IPs (retried until non-empty). This is exactly the AirBridge WfdLegacyHost recipe.
C (OSS Windows) joins via `WlanSetProfile` (profile name `_QS_peer_hotspot_`, WPA2PSK/AES, `<connectionMode>auto`) +
`WlanConnect`, 15 s timeout; this REPLACES the current Wi-Fi association and later restores the old profile.
That is why OSS refuses a hotspot upgrade when a WIFI_LAN channel is active (V, bwu_manager.cc:274-284 on the initiator and
961-976 on the client: the client answers UPGRADE_FAILURE "STA connecting to WIFI_HOTSPOT will destroy WIFI_LAN"; same for
WIFI_DIRECT when the local OS is WINDOWS). Whether Android's closed build has the same guard is UNVERIFIED.

### 2.3 Wi-Fi Direct sequence specifics (V)
Credentials come in two flavours: (a) ssid+password (DIRECT-xx...) = legacy-style group the client joins like a normal Wi-Fi
network, (b) device_name+pin (WFDS / Wi-Fi P2P device discovery): the client discovers the GO by name via
`DeviceInformation.CreateWatcher(WiFiDirectDevice.GetDeviceSelector(AssociationEndpoint))`, pairs with
`WiFiDirectConfigurationMethod::ProvidePin` (GC intent 1; GO intent 14), then `GetConnectionEndpointPairs()` for the IPs and
dials gateway:port. GO side filters the incoming request by the remote device name it learned from the peer's
ConnectionResponse.wifi_direct_device_name (field 10). A WFD medium is only in the common set if the two sides share at least
one WifiDirectAuthType (V, base_pcp_handler.cc:477-515) - so the phone's auth-type list (medium_metadata field 13) decides
whether a PASSWORD-type (legacy) PC-hosted group is acceptable; we must advertise WITH_PASSWORD (1) to it.

### 2.4 Re-key / framing / sequence numbers on the new channel (V)
* Framing: IDENTICAL to the LAN socket: `[u32 big-endian length][bytes]`, same 5 MiB cap (`max_allowed_read_bytes_`), no extra
  preamble, no TLS (V: BaseEndpointChannel::Write does WriteInt(len) + data for hotspot/WFD/LAN alike; only BLE differs).
* The FIRST frame on the new TCP socket (CLIENT_INTRODUCTION, then CLIENT_INTRODUCTION_ACK back) is PLAINTEXT OfflineFrame,
  because the channel is only registered with the endpoint (and encrypted) AFTER that exchange (V: RunUpgradeProtocol runs
  after ReadClientIntroduction/WriteAck; the client writes the introduction before the new channel is handed over).
* **No new handshake, no new UKEY2, no re-derived keys.** `EndpointChannelManager::SetActiveEndpointChannel` calls
  `channel->EnableEncryption(endpoint->context_)`, i.e. the SAME `EncryptionContext` object (same AES/HMAC keys, same two
  sequence counters) that the old channel used. So: SecureMessage + DeviceToDeviceMessage wrapping exactly as NOTES.md 3.5
  and the seq counters CONTINUE (our outbound seq keeps incrementing, inbound expected seq keeps incrementing). The
  LAST_WRITE / SAFE_TO_CLOSE frames sent on the old channel consume sequence numbers in the same counter.
* Hence the strict ordering (V comment at bwu_manager.cc:882-889): every frame that is encrypted before SAFE_TO_CLOSE goes on
  the OLD channel and must be read from the OLD channel first; the new channel only carries seq numbers that follow. This is
  why the new channel's writes are Paused until the peer's SAFE_TO_CLOSE is read. Implementation rule for us:
    1. after we register the new socket: send LAST_WRITE on the old socket (this is the last frame we ever send there
       except SAFE_TO_CLOSE and the plaintext Disconnection),
    2. keep reading the OLD socket (the phone may still have payload chunks in flight, they are still seq-ordered) until we
       read its LAST_WRITE; answer with SAFE_TO_CLOSE (old socket); keep reading old until its SAFE_TO_CLOSE arrives,
    3. then send the plaintext Disconnection on old (do not encrypt: "so the crypto context does not increment"),
       read once (ignore result), close old,
    4. only now send/receive on the new socket (seq continues). Also pause our keep-alive timer between 1 and 4, or
       send keep-alives only on the old socket until step 4.
* Encryption may be disabled on the new channel: UpgradePathInfo.supports_disabling_encryption(7) from H and
  ClientIntroduction.supports_disabling_encryption(2) from C; if BOTH say true, the new channel carries bare OfflineFrames (no
  SecureMessage). OSS sets (7) = `!strategy.RequiresEncryption()`; **P2P_POINT_TO_POINT has requires_encryption=false (V,
  strategy.cc:29-31)** so a stock sender would offer plaintext for Quick Share; the receiver-side enforcement flag
  kEnforceBwuIncomingEncryptionPolicy defaults to false. Therefore: as H OMIT field 7 (=> the client encrypts: client uses
  `local_requires_encryption || !upgrade_path_info.supports_disabling_encryption()`), as C/H on an incoming
  CLIENT_INTRODUCTION with supports_disabling_encryption=true decide by field: if the phone says true and we did not offer
  true, we must still encrypt only if the phone encrypts; UNVERIFIED how the phone behaves when we omit (7): safest is to
  log whether the first post-upgrade frame parses as SecureMessage or as a bare OfflineFrame (first bytes `0A ..` for
  SecureMessage header_and_body vs `08 01 12` for OfflineFrame) and support both.

---------------------------------------------------------------------------------------------------------------------
## 3. Credential fields: PC joins a PHONE-hosted network vs PC HOSTS

| field | PC hosts (we send it) | PC joins (phone sent it to us) |
|---|---|---|
| hotspot.ssid | our WFD legacy SSID (must start `DIRECT-xx` if you want the WFD validator happy; Google uses `DIRECT-<decimal>`), <=32 bytes | the SSID to put in a WLAN profile |
| hotspot.password | 8..64 chars; OSS uses 8 hex | WPA2-PSK passphrase (Android hotspot/GO use WPA2-AES; WPA3/SAE UNVERIFIED) |
| hotspot.port | TCP port of OUR listening socket on the group interface | port to dial |
| hotspot.gateway | OUR IPv4 on the group interface (Windows legacy GO: 192.168.137.1 typical, UNVERIFIED, read it from the adapter) | the PHONE's IP to dial (on Android hotspot/GO it is the gateway, usually 192.168.43.1 or 192.168.49.1) |
| hotspot.frequency | -1 if unknown (what OSS Windows sends without Intel PIE); else MHz (5180 etc.) | hint only; may be a band; do not hard-require. Use to pick scan/5 GHz expectation |
| hotspot.address_candidates | repeated {ip bytes, port}, IPv6 first then IPv4; set gateway/port to the last (IPv4) too | receivers must prefer these and ignore gateway/port; try in order |
| wfd.ssid / password | legacy-group name `DIRECT-xx...` + passphrase (our AirBridge recipe) | join like a normal network (WlanSetProfile) |
| wfd.frequency | REQUIRED field, send -1 if unknown | informational |
| wfd.gateway / port | our IPv4 on the P2P adapter + listen port | dial these (after the join) |
| wfd.device_name / pin | our uppercased computer name; pin "" (ConfirmOnly) like OSS-Windows | phone's P2P device name to watch for; pin to ProvidePin (if empty use push-button/confirm) |
| wfd.ip_v6_address | optional, 16 bytes, link-local, GO should also listen on v6 | optional |

"Stay on the existing Wi-Fi" while joining: NOT possible through the Google reference (WlanConnect on the single STA
interface replaces the association and later restores it). For the PC-hosts case the PC keeps its STA link because the
group is a separate virtual P2P adapter (see 4).

---------------------------------------------------------------------------------------------------------------------
## 4. Which role can this Windows PC play, which the phone accepts

Google's own Windows client (V, wifi_direct_medium.cc 45-60, 223-230): **Windows Wi-Fi Direct GO is compiled out/"disabled by
default"** (IsGOSupported() == false) for these stated reasons: 20-60 % GC connect failure rate, GO sometimes fails to start
after several rounds, and WinRT gives no way to choose the WPS pin in advance. They moved to: **Windows = Wi-Fi Direct GROUP
CLIENT (device-name discovery + ProvidePin), phone = GO, reached through dynamic role switch (UPGRADE_PATH_REQUEST)**. For
"hotspot" Google's Windows build still HOSTS (V, wifi_hotspot_medium.cc StartWifiHotspot) - and it does so with the very same
WiFiDirectAdvertisementPublisher legacy-mode API as AirBridge (so "autonomous GO with LegacySettings" is the Google-sanctioned
Windows SoftAP; the instability note applies to the non-legacy GO).

Options for us, ranked by evidence:

A. **PC hosts a legacy WFD group (AirBridge WfdLegacyHost), advertise as WIFI_HOTSPOT (3) or WIFI_DIRECT (8, ssid/password)**.
   + it is what Google's Windows hotspot medium does; + the PC keeps its STA Wi-Fi (virtual P2P adapter; whether the Qualcomm
   FastConnect 6900 DBS actually keeps the 5 GHz/6 GHz STA up while hosting on the other band is UNVERIFIED, depends on the
   driver; DBS makes it plausible, MCC on one band also works at reduced throughput); + the phone only has to be a plain
   Wi-Fi CLIENT. - Android joining a legacy P2P GO as a hotspot client while it is on LAN: the phone's guard (OSS: refuse
   hotspot upgrade while WIFI_LAN is connected) is UNVERIFIED for GMS; Android 11+/12+ STA concurrency makes the join feasible
   but I could not verify the phone's behaviour. As WIFI_DIRECT with ssid/password the Android side is documented as supported
   (proto comment) but the phone chooses; see 5.
   - Windows `NetworkOperatorTetheringManager` (Mobile Hotspot) is NOT used by Google at all (no source evidence). It also needs
   an internet-sharing source connection and uses the same radio; it cannot coexist with a WFD publisher (ResourceInUse, as
   AirBridge logs `hotspot_active`). UNVERIFIED as a Quick Share medium; use only if A fails.

B. **PC joins a phone-hosted group (phone = GO/hotspot)**. Google's Windows build does this for Wi-Fi Direct (device_name+pin,
   `WiFiDirectDevice`, ProvidePin, no password) and for hotspot (WlanSetProfile+WlanConnect). Needs the phone to host:
   requires (i) us sending UPGRADE_PATH_REQUEST (needs phone to support dynamic role switch: UNVERIFIED) or (ii) the phone
   initiating by itself (it does not, observed). WlanApi join ("netsh wlan add profile / connect") drops the current
   association unless the adapter supports a second concurrent connection; UNVERIFIED on FastConnect 6900 DBS (Windows exposes
   one STA per interface via WlanApi; DBS is a firmware feature, not a second WlanApi interface, to my knowledge, UNVERIFIED).
   Android Wi-Fi Direct / hotspot hosting works only if the phone lists WIFI_DIRECT/HOTSPOT with `medium_role` host bits
   (`support_wifi_direct_group_owner`, `support_wifi_hotspot_host`) - read them from the ConnectionRequest metadata.

C. WIFI_LAN as the upgrade medium (we host a second TCP server on our LAN IP): pointless, same physical path.

Does Android Quick Share join a PC-hosted hotspot as a client at all? **UNVERIFIED** (no Android/GMS source in OSS). Facts
from OSS: the Android-initiated `WifiHotspotBwuHandler::CreateUpgradedEndpointChannel` is generic C++ and the proto says
Android supports WIFI_DIRECT_WITH_PASSWORD, so a PC-hosted SSID/password group is protocol-valid; "does the phone's
build/OEM accept it while on WIFI_LAN" is the experiment in sec 6.

---------------------------------------------------------------------------------------------------------------------
## 5. Which medium the phone will actually pick; preconditions

Selection (V, `ChooseBestUpgradeMedium` / `StripOutUnavailableMediums`): the initiator takes the FIRST medium of the
(priority-ordered) list that is available locally; the list = the remote's ConnectionRequest.mediums ∩ local. For a side
with Wi-Fi LAN available the first entry is WIFI_LAN. **Critical (V, bwu_manager.cc:318-325): if the proposed medium equals
the medium of the current channel the upgrade is ignored** ("already connected over medium"), and TryNextBest/Retry only
retries when the current medium is NOT WIFI_LAN/AWDL (1664-1670). With a WIFI_LAN connection (our case), the reference
therefore NEVER auto-upgrades: WIFI_LAN is considered final. That alone explains "phone sent a type-12 list and nothing
else". To go to hotspot/WFD we must ask for it EXPLICITLY (explicit-medium initiate skips ChooseBest; the only checks left are
the Windows guard above and role availability).

Preconditions / gates in the reference:
 * Only after both CONNECTION_RESPONSEs; initiator = advertiser (us) unless role-switched.
 * Android GC for WFD needs the medium in the common set + a shared WifiDirectAuthType (V, 477-515).
 * HOTSPOT is removed from the supported list when kEnableWifiHotspotClient is false OR `non_disruptive_hotspot_mode`
   (StripOutWifiHotspotMedium): the phone may have dropped HOTSPOT from its real list; it is in the observed list (3), so it
   is allowed.
 * Dynamic role switch gated by flag (default false in OSS).
 * No file-size threshold exists anywhere in OSS BWU code (V: none found in bwu_manager/pcp_handler); Google's Quick Share
   app may call `InitiateBandwidthUpgrade` only for large payloads, UNVERIFIED (closed). No band/5 GHz gate either, except
   `supports_5_ghz`/`ap_frequency` used by `Is5GHzSupported` to pick hotspot band on the host (UNVERIFIED consumer).
 * Encryption policy per 2.4.

Expected phone behaviour (UNVERIFIED, best guess): if it accepts a WIFI_DIRECT ssid/password or HOTSPOT credential it will
tear down its STA only if it has no concurrency; most likely outcomes are (1) UPGRADE_FAILURE (the guard), (2) it joins and
sends CLIENT_INTRODUCTION, (3) silence (it ignores type-4 frames because the app didn't ask for BWU). All three are
distinguishable in the log.

Also check the cheap thing first: ~4 MB/s on a LAN is far below Wi-Fi capability; qs_test.cpp logs every frame in hex
(`raw frame ... Hex`) and has a keep-alive thread plus per-frame crypto: measure waitMs vs procMs (already tracked) before
concluding the link is the bottleneck. A BWU only helps if waitMs dominates.

---------------------------------------------------------------------------------------------------------------------
## 6. Minimal experiment ordering and what to log

0. Logging first (no protocol change): on the phone's ConnectionRequest dump `mediums`(5), full `medium_metadata`(7) (esp.
   medium_role(12) bits, supported_wifi_direct_auth_types(13), supports_5_ghz, ap_frequency, bssid), keep_alive fields; on
   the type-12 frame dump supported_medium list and is_request; on EVERY type-4 frame dump the full hex + event_type. Log every
   OfflineFrame type seen after ConnectionResponse (so we see if the phone ever sends 4/UPGRADE_*).
1. Reply to type 12 with a type-12 frame listing `5` only, then `5,8,3`, `is_request` unset: re-run, log whether the phone
   changes behaviour (expected: no).
2. Send UPGRADE_PATH_AVAILABLE(medium=WIFI_LAN, wifi_lan_socket=our LAN ip:new port, ack-cap=1) after our ACCEPT of the
   Introduction. Purpose: prove the whole NEW-channel machinery (listener, plaintext CLIENT_INTRODUCTION/ACK, LAST_WRITE/
   SAFE_TO_CLOSE, seq continuity, plaintext Disconnection on old) with ZERO radio risk. Note: reference clients may ignore
   it when the medium equals the current one (they do not run this check on the receiving side for path-available, only the
   initiator does); if the phone answers UPGRADE_FAILURE or nothing, log it. WifiLanSocket (V): ip_address(1,bytes 4), wifi_port(2),
   address_candidates(3). Frame: medium=5, `1A <len> {0A 04 <ip4> | 10 <port> | 1A <len>{0A 04 ip | 10 port}}`.
   (If it works, the transfer continues on the second socket: that already validates sec 2.4 byte rules. It cannot speed up.)
3. WIFI_DIRECT with ssid/password (AirBridge WfdLegacyHost, creds ssid `DIRECT-xx...`, 8-char passphrase, frequency -1,
   gateway = P2P adapter IPv4, port = listening port, supports_client_introduction_ack, NO supports_disabling_encryption).
   Log: publisher status, FromIdAsync, whether a station joins (`ConnectionRequested` fires), time to join, IP assigned,
   incoming TCP accept, first frame hex. Only start before the file bytes begin (right after ACCEPT) so a failure costs
   nothing; keep serving on the old socket while waiting (timeout ~10-15 s, then tear the group down).
4. Same group advertised as WIFI_HOTSPOT (3) with the hotspot credential layout (field numbers differ! gateway=4, freq=5).
5. Role-switch variant: send UPGRADE_PATH_REQUEST(medium=8 then 3, mediums, our MediumRole{gc=1 (WFD client), hotspot_client=1,
   go=0 or 1 per what we really can do}) and watch for an inbound UPGRADE_PATH_AVAILABLE with wifi_direct_credentials
   (device_name+pin) or hotspot credentials; then join as client (WiFiDirectDevice / WlanApi). Log the credentials fully
   (mask the password in shipped logs).
6. For each attempt log: timestamps for each step, any UPGRADE_FAILURE (+ medium), TCP close reasons, first post-upgrade
   frame (SecureMessage vs bare), seq numbers in/out around the switch, throughput before/after (bytes/s over 2 s windows),
   adapter list / SSIDs / frequency (WlanQueryInterface current connection) to prove the STA link stayed or dropped.

Top risks: (1) in the reference a WIFI_LAN connection is never upgraded and the phone's closed GMS may be equal or stricter
(guard against hotspot/WFD while on LAN), so the phone may answer UPGRADE_FAILURE or ignore us; (2) Windows GO/legacy group
instability (Google disabled it: 20-60 % failures, start failures) and a single radio dropping the Wi-Fi uplink; (3) sequence-
number/ordering mistakes at the switch (shared crypto context, old-channel drain order) silently corrupt the session.
