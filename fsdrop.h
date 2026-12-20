// FrameShell Drop: moves files between this PC and a phone through a small web page on the local network.
// The PC offers files on the page; the phone opens it (by scanning a QR code) to download them, and uploads files back from the
// same page. No app on the phone, no cloud. Lives in its own translation unit (fsdrop.cpp) because Winsock and the big Windows
// headers of the bar do not mix.
#pragma once
#include <string>
#include <vector>

namespace fsdrop {

struct Item {
    std::wstring name, path;
    bool ok = false;
    unsigned long long when = 0, size = 0;  // GetTickCount64 at the end, bytes
};

struct Snapshot {
    bool on = false, listening = false;
    std::wstring err;                       // why it is not listening
    std::wstring url;                       // the address the phone opens, empty until the page is up
    size_t offered = 0;                     // files waiting on the page for the phone
    std::vector<Item> recent;               // received from the phone, newest first
    unsigned ver = 0;                       // changes whenever anything above does
};

struct Config {
    std::wstring dir;       // where files from the phone go
    std::wstring name;      // shown as the page heading
    std::wstring logPath;   // a log file, or empty
};

void Start(const Config& c);      // idempotent; starts the page
void Stop();
void Configure(const Config& c);  // new folder / name, without restarting
Snapshot Snap();
std::vector<std::wstring> TakeEvents();  // short messages ("Received photo.jpg") for a toast; each is returned once
void Offer(const std::vector<std::wstring>& paths);  // put files on the page for the phone to download
void ClearOffers();

}  // namespace fsdrop
