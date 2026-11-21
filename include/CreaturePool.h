#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[4];
};
}

class CreaturePool {
public:
    CreaturePool(const std::wstring& name);
    std::wstring nameMember;  // +0x0 own, 1 files; also: std::wstring name (structs.csv, 1 files)
    int pad10[3];
    bool flag1C;  // +0x1C own, 1 files; also: bool available (structs.csv, 1 files)
    char pad_001D[0x3];  // +0x1D to the end, unproven
};
