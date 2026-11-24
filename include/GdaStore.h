#pragma once

#include "C2DASource.h"

namespace ECBase { class ECString; }

class GdaStore {
public:
    char pad0[0x34];
    GdaStore();
    ~GdaStore();
    C2DASource* FindTable(unsigned int tableId);
    // 0x004E0590: the table whose name hashes (trimmed, lowercased, Crc32) to a key of the name map.
    C2DASource* FindTableByName(ECBase::ECString* name);
    void LoadEnvironmentTables();
    void Load();
};
