// Candidate for 0x00629FD0 QuickslotEntry::QuickslotEntry.
#include <windows.h>

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk[7];
};
}

class CResRef {
public:
    void* FromCString(char* name);
    int unk[17];
};

class QuickslotEntry {
public:
    QuickslotEntry();
    int unk0;
    std::wstring name;
    CResRef resRef;
    int unk64;
    bool flag68;
};

// FUNCTION: 0x00629FD0
QuickslotEntry::QuickslotEntry() : unk0(0)
{
    resRef.FromCString("");
    unk64 = -1;
    flag68 = true;
}
