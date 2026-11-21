#pragma once

namespace std {
struct wstring {
    int unk00;
    union {
        wchar_t* chars;
        wchar_t buffer[8];
    };
    unsigned length;
    unsigned capacity;
    wstring();
    ~wstring();
};
}

namespace ECFileAccess {
class DirectoryEntry {
public:
    std::wstring name;
    unsigned unk1C;
    union {
        unsigned __int64 unk20;
        struct { int unk20low; int unk24; };
    };
    unsigned unk28;
    char unk2C;

    DirectoryEntry();
    bool operator<(const DirectoryEntry& other) const;
};
}
