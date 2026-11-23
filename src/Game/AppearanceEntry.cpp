#include "../../include/AppearanceCache/AppearanceEntry.h"
#include "VC8StringOperations.h"
// CRules embeds an older, shorter C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"
#undef C2DASource
#include "C2DASource.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

// From src/Game/0x00748370_AppearanceCache_AppearanceEntry_Load.cpp
// FUNCTION: 0x00748370
void AppearanceCache::AppearanceEntry::Load() {
    C2DASource* table = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(2));
    if (table != 0) {
        unsigned k = key;
        unsigned rowIndex = table->FindRow(k);
        table->GetStringByRowIndex(rowIndex, 0x500976ec, &s0C);
        table->GetStringByRowIndex(rowIndex, 0xde80b418, &s28);
        table->GetStringByRowIndex(rowIndex, 0x4375dac6, &s44);
        table->GetStringByRowIndex(rowIndex, 0xd56e6e09, &s60);
        table->GetStringByRowIndex(rowIndex, 0x367842f0, &s7C);
        table->GetBoolByRowIndex(rowIndex, 0xb0eac96b, &flag98.v);
        table->GetIntByRowIndex(rowIndex, 0x9274062d, &i9C.v);
        table->GetIntByRowIndex(rowIndex, 0x88d2a3e7, &iA0.v);
        table->GetIntByRowIndex(rowIndex, 0x744dfb70, &iA4.v);
        table->GetFloatByRowIndex(rowIndex, 0xd11fce15, &fA8.x);
        table->GetFloatByRowIndex(rowIndex, 0x9b8a2cbe, &fA8.y);
        table->GetIntByRowIndex(rowIndex, 0xb6d228cd, &iB0.v);
    }
}

// From src/Game/0x0074A260_AppearanceCache_AppearanceEntry_AppearanceEntry.cpp
// FUNCTION: 0x0074A260
AppearanceCache::AppearanceEntry::AppearanceEntry() {
}

namespace AppearanceCache { class __declspec(novtable) AppearanceEntry; }

// From src/Game/0x0074A390_AppearanceCache_AppearanceEntry_AppearanceEntry.cpp
// FUNCTION: 0x0074A390
AppearanceCache::AppearanceEntry::~AppearanceEntry() {
}


