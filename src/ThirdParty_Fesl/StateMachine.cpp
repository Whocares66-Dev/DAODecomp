// FLAGS: /O2 /Ob2 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/StateMachine.h"
#include "Fesl/ConnectionStateHandler.h"

extern const float DAT_00AE1998;
extern Fesl::FeslHandlerNode *DAT_00BF149C;

// Restores the base table and empties the handler map (the scalar deleting destructor expands it inline).
// FUNCTION: 0x0042C420
Fesl::StateMachine::~StateMachine()
{
}

// FUNCTION: 0x0042C430
void Fesl::StateMachine::EnterState(unsigned key, const void *arg)
{
    if (activeHandler)
    {
        unk28 = activeHandler->key;
        activeHandler->OnDeactivate(key);
        activeHandler = 0;
    }
    unsigned saved = key;
    HandlerMap *map = &table;
    HandlerMap::Iterator result = map->Find(saved);
    ConnectionStateHandler *handler =
        result.entry == map->buckets[map->bucketCount] ? 0 : static_cast<ConnectionStateHandler *>(result.entry->value);
    activeHandler = handler;
    if (handler)
        handler->OnActivate(arg);
}

// Scalar deleting destructor emitted for the callback dispatcher.
// FUNCTION: 0x0042EB70 Fesl::StateMachine::`scalar deleting destructor'

// FUNCTION: 0x0042EF70 Fesl::StateMachine::StateMachine
Fesl::StateMachine::StateMachine()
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
void Fesl::StateMachine::RegisterHandler(unsigned key, StateHandler *handler)
{
    HandlerMap::InsertValue value;
    value.key = key;
    value.handler = handler;
    HandlerMap::InsertHint hint;
    hint.enabled = false;
    table.Insert(value, hint);
    handler->key = key;
}

extern const float DAT_00AE1998 = 2.0f;
Fesl::FeslHandlerNode *DAT_00BF149C;
