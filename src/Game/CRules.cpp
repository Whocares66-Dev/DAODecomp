#include "../../include/CRules.h"

extern CRules* g_rules;

class ECMemory {
public:
    static void operator_delete(void* p);
};

void operator delete(void* p);

// From src/Game/0x005B6BA0_CRules_GetStringByRowId.cpp
// FUNCTION: 0x005B6BA0
bool __stdcall CRules::GetStringByRowId(int tableId, int rowId, int columnId, void* outString)
{
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table && rowId >= 0) {
        return table->GetStringByRowId(rowId, columnId, outString);
    }
    return false;
}

// From src/Game/0x00A2CB60_CRules_PurgeUnused.cpp
// FUNCTION: 0x00A2CB60
void CRules::PurgeUnused()
{
    if (unk8) {
        unk8->PurgeUnused();
    }
}

// From src/Game/0x00A2CB70_CRules_CRules.cpp
// FUNCTION: 0x00A2CB70
CRules::~CRules()
{
    GdaStore* store = gdaStore;
    if (store) {
        store->~GdaStore();
        ECMemory::operator_delete(store);
        gdaStore = 0;
    }
    PlaceableStateTableCache* cache = unk8;
    if (cache) {
        cache->~PlaceableStateTableCache();
        ECMemory::operator_delete(cache);
        unk8 = 0;
    }
}

// From src/Game/0x00A2CBC0_CRules_Load.cpp
// FUNCTION: 0x00A2CBC0
void CRules::Load()
{
    if (gdaStore == 0) {
        gdaStore = new GdaStore();
    }
    gdaStore->LoadEnvironmentTables();
    gdaStore->Load();
}

// From src/Game/0x00A2CC40_CRules_GetString.cpp
// FUNCTION: 0x00A2CC40
bool CRules::GetString(unsigned int tableId, unsigned int a, unsigned int b, void* c)
{
    C2DASource* table = gdaStore->FindTable(tableId);
    if (table != 0) {
        return table->GetStringByRowId(a, b, c);
    }
    return false;
}

// From src/Game/0x00A2CC80_CRules_GetFloat.cpp
// FUNCTION: 0x00A2CC80
bool CRules::GetFloat(unsigned int table, unsigned int row, unsigned int column, float* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetFloatByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CCC0_CRules_GetInt.cpp
// FUNCTION: 0x00A2CCC0
bool CRules::GetInt(unsigned int table, unsigned int row, unsigned int column, int* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetIntByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CD00_CRules_GetBool.cpp
// FUNCTION: 0x00A2CD00
bool CRules::GetBool(int table, unsigned int row, unsigned int column, unsigned char* out)
{
    C2DASource* src = gdaStore->FindTable(table);
    if (src) {
        return src->GetBoolByRowId(row, column, out);
    }
    return false;
}

// From src/Game/0x00A2CD40_CRules_FindRow.cpp
// FUNCTION: 0x00A2CD40
int CRules::FindRow(unsigned int tableId, unsigned int key)
{
    C2DASource* src = gdaStore->FindTable(tableId);
    if (src) {
        return src->FindRow(key);
    }
    return -1;
}

// From src/Game/0x00A2CD70_CRules_GetGlobalFloat.cpp
// FUNCTION: 0x00A2CD70
float CRules::GetGlobalFloat(unsigned int row, unsigned int columnHash, float defaultValue)
{
    C2DASource* table = g_rules->gdaStore->FindTable(0x69);
    if (table) {
        table->GetFloatByRowId(row, columnHash, &defaultValue);
    }
    return defaultValue;
}

// From src/Game/0x00A2CDC0_CRules_CRules.cpp
// FUNCTION: 0x00A2CDC0
CRules::CRules()
{
    gdaStore = 0;
    unk8 = new PlaceableStateTableCache();
}
