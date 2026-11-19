// Candidate for 0x00401C50 ECFileAccess::DirectoryEntry::DirectoryEntry.

namespace std {
struct wstring {
    int pad[5];
    wstring();
    ~wstring();
};
}

namespace ECFileAccess {
class DirectoryEntry {
public:
    std::wstring name;
    int unk14[3];
    int unk20;
    int unk24;
    int unk28;
    char unk2C;
    DirectoryEntry();
};
}

// FUNCTION: 0x00401C50
ECFileAccess::DirectoryEntry::DirectoryEntry()
{
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
}
