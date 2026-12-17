#pragma once

#include "Container12.h"

#include "C2DASource.h"
#include "GdaStore.h"

class PlaceableStateTable;
namespace ECBase
{
class ECString;
}
class PlaceableStateTableCache : public Container12<PlaceableStateTable>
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
    bool GetString(unsigned int tableId, unsigned int a, unsigned int b, ECBase::ECString *c);
    bool GetFloat(unsigned int table, unsigned int row, unsigned int column, float *out);
    bool GetInt(unsigned int table, unsigned int row, unsigned int column, int *out);
    bool GetBool(int table, unsigned int row, unsigned int column, bool *out);
    int FindRow(unsigned int tableId, unsigned int key);
    static float GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue);
    CRules();
    GdaStore *gdaStore;                                 // +0x4
    PlaceableStateTableCache *placeableStateTableCache; // +0x8
};
