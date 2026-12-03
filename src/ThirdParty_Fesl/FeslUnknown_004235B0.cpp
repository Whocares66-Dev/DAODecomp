// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_004235B0.h"
#include "Fesl/ConnectionManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/ConnectionManagerImpl.h"
#include <new>
#include <stdio.h>
#include <stdlib.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;
extern Fesl::ConnectionManagerImpl *DAT_00C1DA20;

// FUNCTION: 0x0041E260
Fesl::ConnectionManagerImpl *FUN_0041E260()
{
    return DAT_00C1DA20;
}

namespace Fesl
{

// FUNCTION: 0x00423500
void FeslUnknown_004235B0::FUN_00423500(int value, int *error)
{
    if (value != currentValue)
    {
        currentValue = value;
        for (Entry *entry = entries; entry < entries + 8; ++entry)
        {
            if (entry->listener)
                entry->listener->OnStateChange(value, entry->connection, error);
        }
    }
}

// FUNCTION: 0x00423550
void FeslUnknown_004235B0::FUN_00423550(ConnectionStateListener *listener, TransactorImpl *connection)
{
    for (Entry *entry = entries; entry < entries + 8; ++entry)
    {
        if (!entry->listener)
        {
            entry->listener = listener;
            entry->connection = connection;
            return;
        }
    }
}

// FUNCTION: 0x00423580
void FeslUnknown_004235B0::FUN_00423580(ConnectionStateListener *listener)
{
    Entry *entry = entries;
    Entry *end = entries + 8;
    if (!(entry < end))
        return;
loop:
    if (entry->listener == listener)
        goto clear;
    ++entry;
    if (entry < end)
        goto loop;
    return;
clear:
    entry->listener = 0;
    entry->connection = 0;
}

__forceinline void FeslUnknown_004235B0::operator delete(void *memory)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0)
        DAT_00C1D9E0->vf08_Free(memory, 0);
    else
        free(memory);
}

__forceinline FeslUnknown_004235B0::FeslUnknown_004235B0()
{
    currentValue = 0;
}

// FUNCTION: 0x004235B0 Fesl::FeslUnknown_004235B0::`scalar deleting destructor'

// FUNCTION: 0x00423600 Fesl::FeslUnknown_00423600::`scalar deleting destructor'

// FUNCTION: 0x00423620
FeslUnknown_004235B0 *FUN_00423620()
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    void *memory;
    if (DAT_00C1D9E0)
        memory = DAT_00C1D9E0->vf07_Allocate(sizeof(FeslUnknown_004235B0), 0);
    else
        memory = malloc(sizeof(FeslUnknown_004235B0));
    if (memory)
        return new (memory) FeslUnknown_004235B0;
    return 0;
}

} // namespace Fesl
