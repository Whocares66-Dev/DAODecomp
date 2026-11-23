#pragma once

#include "C2DASource.h"

class GdaStore {
public:
    char pad0[0x34];
    GdaStore();
    ~GdaStore();
    C2DASource* FindTable(unsigned int tableId);
    void LoadEnvironmentTables();
    void Load();
};
