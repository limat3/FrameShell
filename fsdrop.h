// FrameShell Drop: receives files and text from Android's Quick Share (Nearby Share). The phone needs no app: this PC shows up in
// its Share > Quick Share sheet. Native Winsock + CNG, no third-party code; the protocol notes are in quickshare/NOTES.md.
// Lives in its own translation unit (fsdrop.cpp) because Winsock and the big Windows headers of the bar do not mix.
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
    bool busy = false;                      // a phone is connected
    bool sending = false, scanning = false;  // busy because we are sending, or looking for phones
    std::vector<std::wstring> phones;         // phones in Quick Share receive mode, found on this network
    std::wstring peer, pin;                 // who, and the 4 digits both screens show
    bool pending = false;                   // waiting for Accept / Decline
    std::wstring pendText;                  // "Tamilselvan's phone wants to send 2 files (83 MB)"
    std::wstring curName;                   // the file being received
    unsigned long long total = 0, got = 0;  // of the whole transfer
    double bps = 0;
    std::vector<Item> recent;               // newest first
    unsigned ver = 0;                       // changes whenever anything above does
};

struct Config {
    std::wstring dir;       // where received files go
    std::wstring name;      // what the phone shows, e.g. "FrameShell Drop"
    std::wstring logPath;   // a log file, or empty
    bool autoAccept = false;
};

void Start(const Config& c);      // idempotent; starts listening and advertising
void Stop();
void Configure(const Config& c);  // new folder / name / auto-accept, without restarting
Snapshot Snap();
void Answer(bool accept);         // the user's choice for the pending request
std::vector<std::wstring> TakeEvents();  // short messages ("Received photo.jpg") for a toast; each is returned once
void Scan();                                                     // look for phones (about 2.5 s), result in Snapshot.phones
void BleWake(bool on);   // Bluetooth LE "someone wants to share" beacon, on while looking for phones
void SendFiles(const std::vector<std::wstring>& paths, int phone);  // phone: index in Snapshot.phones, or -1 to look and take the first
void SendText(const std::wstring& text, int phone);

}  // namespace fsdrop
