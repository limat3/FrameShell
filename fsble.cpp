// Bluetooth LE side of FrameShell Drop: the "somebody wants to share" beacon that makes a nearby Android phone in Quick Share's
// receive mode start answering on the network. Kept in its own file because C++/WinRT and Winsock do not share a translation unit well.
#include <exception>
#include <windows.h>
#include <unknwn.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Devices.Bluetooth.Advertisement.h>
#include <winrt/Windows.Storage.Streams.h>
#include "fsdrop.h"

namespace fsdrop {
namespace {
using namespace winrt::Windows::Devices::Bluetooth::Advertisement;
BluetoothLEAdvertisementPublisher g_pub{nullptr};
}

void BleWake(bool on) {
    try {
        winrt::init_apartment(winrt::apartment_type::multi_threaded);
    } catch (...) {}
    try {
        if (!on) { if (g_pub) { g_pub.Stop(); g_pub = nullptr; } return; }
        if (g_pub) return;
        // service data, UUID 0xFE2C (the Fast Initiation beacon), then 0xFC 0x12 0x8E 0x01 0x42 and zeros
        static const uint8_t body[] = {0x2C, 0xFE, 0xFC, 0x12, 0x8E, 0x01, 0x42, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        BluetoothLEAdvertisementDataSection sec;
        winrt::Windows::Storage::Streams::DataWriter w;
        w.WriteBytes(winrt::array_view<const uint8_t>(body, body + sizeof body));
        sec.DataType(0x16);
        sec.Data(w.DetachBuffer());
        BluetoothLEAdvertisement adv;
        adv.DataSections().Append(sec);
        g_pub = BluetoothLEAdvertisementPublisher(adv);
        g_pub.Start();
    } catch (...) {}
}
}  // namespace fsdrop
