#pragma once

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wchar_t* s);
    char pad[0x1c];
};
}

class CombatTreeSetRecord {
public:
    CombatTreeSetRecord();
    int weaponSet;  // +0x0 own, 1 files; also: int styleId (used, 1 files)
    std::wstring name;  // +0x4 own, 1 files; also: std::wstring nameA (used, 1 files); overlapped by weaker: int unk1C +0x1C
    std::wstring desc;  // +0x20 own, 1 files; also: std::wstring nameB (used, 1 files)
};

