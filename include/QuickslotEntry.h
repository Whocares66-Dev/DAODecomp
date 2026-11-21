#pragma once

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
    int unk0;  // +0x0 own, 1 files; also: ? unk0 (used, 1 files)
    std::wstring name;  // +0x4 own, 2 files
    CResRef resRef;  // +0x20 own, 1 files [width from tsv]
    int unk64;  // +0x64 own, 1 files
    bool flag68;  // +0x68 own, 1 files
};
