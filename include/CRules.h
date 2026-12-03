#pragma once

#include "Container12.h"

#include "C2DASource.h"
#include "GdaStore.h"

class PlaceableStateTable;
namespace ECBase
{
class ECString;
}
class PlaceableStateTableCache : public Container12
{
  public:
    PlaceableStateTableCache()
    {
    }
    ~PlaceableStateTableCache();
    void PurgeUnused();
    PlaceableStateTable *Acquire(const ECBase::ECString *tableName); // 0x00A3BE40
};

class CRules
{
  public:
    virtual ~CRules(); // slot 0, 0x00A2CE50
    static bool __stdcall GetStringByRowId(int tableId, int rowId, int columnId, void *outString);
    void PurgeUnused();
    void Load();
    void Reload(); // 0x00A2CE70
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, void *c);
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float *out);
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int *out);
    bool GetBool(int table, unsigned int row, unsigned int column, unsigned char *out);
    int FindRow(unsigned int tableId, unsigned int key);
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
    CRules();
    GdaStore *gdaStore;                                 // +0x4 own, 60 files; also: int unk4 (own, 1 files), ?
                                                        // gdaStore (used, 1 files)
    PlaceableStateTableCache *placeableStateTableCache; // +0x8 own, 5 files
};
