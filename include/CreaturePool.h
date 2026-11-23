#pragma once

#include "VC8StringOperations.h"

class CreaturePool {
public:
    CreaturePool(const std::wstring& name);
    std::wstring nameMember;  // +0x0 own, 1 files; also: std::wstring name (structs.csv, 1 files)
    bool flag1C;  // +0x1C own, 1 files; also: bool available (structs.csv, 1 files)
    char pad_001D[0x3];  // +0x1D to the end, unproven
};
