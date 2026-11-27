#pragma once
#include <map>
#include <stddef.h>

#include "C2DASource.h"

namespace ECBase { class ECString; }
class M2DA;

class GdaStore {
public:
    std::map<unsigned int, C2DASource*> environmentTables;  // +0x00
    char pad0C[0x08];                                       // +0x0C
    std::map<unsigned int, C2DASource*> nameMap;            // +0x14
    char pad20[0x08];                                       // +0x20
    C2DASource** tableSlots;                                // +0x28
    int tableSlotCount;                                     // +0x2C
    M2DA* unk30;                                            // +0x30

    GdaStore();                                                                 // 0x004E0A90
    ~GdaStore();                                                                // 0x004E0B30
    C2DASource* FindTable(unsigned int tableId);                                // 0x004DF580
    // 0x004E0590: the table whose name hashes (trimmed, lowercased, Crc32) to a key of the name map.
    C2DASource* FindTableByName(ECBase::ECString* name);                        // 0x004E0590
    int LoadEnvironmentTables();                                                // 0x004E0EA0
    void Load();                                                                // 0x004E0BF0
    void DeleteIndexedTables();                                                 // 0x004DF940
    bool GetRowId(int row, int* value);                                         // 0x004DF4F0
    bool GetRowWorksheet(int row, ECBase::ECString* text);                      // 0x004DF530
    void BuildTable(int slot, ECBase::ECString* worksheetName, void* fileList); // 0x004E0690
};
typedef char GdaStore_off_nameMap[offsetof(GdaStore, nameMap) == 0x14 ? 1 : -1];
typedef char GdaStore_off_tableSlots[offsetof(GdaStore, tableSlots) == 0x28 ? 1 : -1];
typedef char GdaStore_size[sizeof(GdaStore) == 0x34 ? 1 : -1];
