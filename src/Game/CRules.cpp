// The original translation unit of the object 0x00A2CB60..0x00A2CE80 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include <limits>
#include "CRules.h"
#include "PooledList.h"

// GdaStore expands one level of _Erase in DeleteIndexedTables. Preserve normal inlining for range erase.
typedef Map<unsigned int, M2DA *>::Tree IndexedTableTree;
template IndexedTableTree::iterator IndexedTableTree::_Mybase::erase(IndexedTableTree::iterator,
                                                                     IndexedTableTree::iterator);

extern CRules *g_rules;

void operator delete(void *p) throw();

namespace ECBase
{
class ECString;
}

// From src/Game/0x00A2CB60_CRules_PurgeUnused.cpp
// FUNCTION: 0x00A2CB60
void CRules::PurgeUnused()
{
    if (placeableStateTableCache)
    {
        placeableStateTableCache->PurgeUnused();
    }
}

// From src/Game/0x00A2CB70_CRules_CRules.cpp
// FUNCTION: 0x00A2CB70
CRules::~CRules()
{
    GdaStore *store = gdaStore;
    if (store)
    {
        store->~GdaStore();
        ::operator delete(store);
        gdaStore = 0;
    }
    PlaceableStateTableCache *cache = placeableStateTableCache;
    if (cache)
    {
        cache->~PlaceableStateTableCache();
        ::operator delete(cache);
        placeableStateTableCache = 0;
    }
}

// From src/Game/0x00A2CBC0_CRules_Load.cpp
// FUNCTION: 0x00A2CBC0
void CRules::Load()
{
    if (gdaStore == 0)
    {
        gdaStore = new GdaStore();
    }
    gdaStore->LoadEnvironmentTables();
    gdaStore->Load();
}

// From src/Game/0x00A2CC40_CRules_GetString.cpp
// FUNCTION: 0x00A2CC40
bool CRules::GetString(unsigned int tableId, unsigned int a, unsigned int b, ECBase::ECString *c)
{
    C2DASource *table = gdaStore->FindTable(tableId);
    if (table != 0)
    {
        return table->GetStringByRowId(a, b, c);
    }
    return false;
}

// From src/Game/0x00A2CC80_CRules_GetFloat.cpp
// FUNCTION: 0x00A2CC80
bool CRules::GetFloat(unsigned int table, unsigned int row, unsigned int column, float *out)
{
    C2DASource *src = gdaStore->FindTable(table);
    if (src)
    {
        return src->GetFloatByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CCC0_CRules_GetInt.cpp
// FUNCTION: 0x00A2CCC0
bool CRules::GetInt(unsigned int table, unsigned int row, unsigned int column, int *out)
{
    C2DASource *src = gdaStore->FindTable(table);
    if (src)
    {
        return src->GetIntByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CD00_CRules_GetBool.cpp
// FUNCTION: 0x00A2CD00
bool CRules::GetBool(int table, unsigned int row, unsigned int column, unsigned char *out)
{
    C2DASource *src = gdaStore->FindTable(table);
    if (src)
    {
        return src->GetBoolByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CD40_CRules_FindRow.cpp
// FUNCTION: 0x00A2CD40
int CRules::FindRow(unsigned int tableId, unsigned int key)
{
    C2DASource *src = gdaStore->FindTable(tableId);
    if (src)
    {
        return src->FindRow(key);
    }
    return -1;
}

// From src/Game/0x00A2CD70_CRules_GetGlobalFloat.cpp
// FUNCTION: 0x00A2CD70
float CRules::GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue)
{
    C2DASource *table = g_rules->gdaStore->FindTable(0x69);
    if (table)
    {
        table->GetFloatByRowId(row, columnHash, &defaultValue);
    }
    return defaultValue;
}

// From src/Core/0x00A2CDA0_PooledList_PooledList.cpp
// FUNCTION: 0x00A2CDA0
Container12::~Container12()
{
    PooledList *p = data;
    if (p != 0)
    {
        p->Clear();
        ::operator delete(p);
    }
}

// From src/Game/0x00A2CDC0_CRules_CRules.cpp
// FUNCTION: 0x00A2CDC0
CRules::CRules()
{
    gdaStore = 0;
    placeableStateTableCache = new PlaceableStateTableCache();
}

// FUNCTION: 0x00A2CE70
void CRules::Reload()
{
    Load();
}

static float DAT_00c4be08 = std::numeric_limits<float>::infinity();

// FUNCTION: 0x00AD4760 `dynamic initializer for 'DAT_00c4be08''
