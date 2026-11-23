#pragma once

#include "VC8StringOperations.h"

class WeaponSetRecord {
public:
    WeaponSetRecord(int id, const std::wstring& tree, const std::wstring& overlay);
    int styleId;  // +0x0 own, 1 files
    std::wstring nameA;  // +0x4 own, 1 files
    std::wstring nameB;  // +0x20 own, 1 files
};
