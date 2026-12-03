// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042C430.h"
#include "Fesl/FeslUnknown_0041D430.h"

extern float DAT_00AE1998;
extern Fesl::FeslHandlerNode *DAT_00BF149C;

// FUNCTION: 0x0042C430
void Fesl::FeslUnknown_0042C430::FUN_0042C430(unsigned key, int arg)
{
    if (activeHandler)
    {
        unk28 = activeHandler->key;
        activeHandler->OnDeactivate(key);
        activeHandler = 0;
    }
    unsigned saved = key;
    FeslUnknown_0042A150 *map = &table;
    FeslUnknown_0042A150::Iterator result = map->FUN_0042A1B0(saved);
    FeslUnknown_0041D430 *handler =
        result.entry == map->buckets[map->bucketCount] ? 0 : static_cast<FeslUnknown_0041D430 *>(result.entry->value);
    activeHandler = handler;
    if (handler)
        handler->OnActivate(arg);
}

// FUNCTION: 0x0042C420
void Fesl::FeslUnknown_0042C430::FUN_0042C420()
{
    this->FeslUnknown_0042C430::~FeslUnknown_0042C430();
}

// Scalar deleting destructor emitted for the callback dispatcher.
// FUNCTION: 0x0042EB70 Fesl::FeslUnknown_0042C430::`scalar deleting destructor'

// FUNCTION: 0x0042EF70 Fesl::FeslUnknown_0042C430::FeslUnknown_0042C430
Fesl::FeslUnknown_0042C430::FeslUnknown_0042C430()
{
    table.growth.loadFactor = 1.0f;
    table.growth.growthFactor = DAT_00AE1998;
    table.bucketCount = 1;
    table.buckets = &DAT_00BF149C;
    table.count = 0;
    table.growth.threshold = 0;
    activeHandler = 0;
    unk28 = -1;
}

// FUNCTION: 0x0042EFB0
void Fesl::FeslUnknown_0042C430::FUN_0042EFB0(unsigned key, StateHandler *handler)
{
    FeslUnknown_0042A150::InsertValue value;
    value.key = key;
    value.handler = handler;
    FeslUnknown_0042A150::InsertHint hint;
    hint.enabled = false;
    table.FUN_0042E620(value, hint);
    handler->key = key;
}

float DAT_00AE1998 = 2.0f;
Fesl::FeslHandlerNode *DAT_00BF149C;
