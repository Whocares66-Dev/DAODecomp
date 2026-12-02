// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00433210.h>
#include <intrin.h>

// Dispatches a callback to live entries and the extra entry.
// FUNCTION: 0x00433210
void Fesl::FeslUnknown_00433210::FUN_00433210(Callback callback)
{
    void **end = entries.last;
    ++dispatchDepth;
    for (void **entry = entries.first; entry != end; ++entry)
    {
        if (*entry)
        {
            callback(*entry);
        }
    }
    if (extraEntry)
    {
        callback(extraEntry);
    }
    --dispatchDepth;
}

// FUNCTION: 0x00433250
unsigned Fesl::FeslUnknown_00433210::FUN_00433250() const
{
    unsigned count = 0;
    for (void **entry = entries.first; entry != entries.last; ++entry)
        ++count;
    return count;
}

// FUNCTION: 0x00437E20
void Fesl::FeslUnknown_00433210::FUN_00437E20(Callback2 callback, int a, int b)
{
    void **end = entries.last;
    ++dispatchDepth;
    for (void **entry = entries.first; entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, a, b);
    }
    if (extraEntry)
        callback(extraEntry, a, b);
    --dispatchDepth;
}

// FUNCTION: 0x00438090
void Fesl::FeslUnknown_00433210::FUN_00438090(Callback1 callback, int arg)
{
    void **end = entries.last;
    ++dispatchDepth;
    for (void **entry = entries.first; entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, arg);
    }
    if (extraEntry)
        callback(extraEntry, arg);
    --dispatchDepth;
}

// FUNCTION: 0x004380E0
void Fesl::FeslUnknown_00433210::FUN_004380E0(Callback3 callback, int a, int b, int c)
{
    void **end = entries.last;
    ++dispatchDepth;
    for (void **entry = entries.first; entry != end; ++entry)
    {
        if (*entry)
            callback(*entry, a, b, c);
    }
    if (extraEntry)
        callback(extraEntry, a, b, c);
    --dispatchDepth;
}

// Registers an entry once, reusing a vacant slot when no dispatch is active.
// FUNCTION: 0x00440390
void Fesl::FeslUnknown_00433210::FUN_00440390(void *value)
{
    void *const entry = value;
    void **slot = entries.first;
    void **cursor = entries.last;
    while (slot != cursor)
    {
        if (*slot == entry)
            return;
        ++slot;
    }

    FeslUnknown_00442DD0 *array = &entries;
    if (!dispatchDepth)
    {
        void **end = cursor;
        // HACK(0x00440390): both arms are the same and are merged after register allocation, so the test on
        // `cursor` emits nothing. It keeps the old `cursor` (edx) live past `end = cursor`, so `end` cannot share
        // edx and takes ecx: the exe's `mov ecx,edx` before the loop. Reusing `cursor` as the scan cursor keeps
        // the copy from being propagated away.
        if (cursor) // HACK(0x00440390): phantom test
            cursor = array->first;
        else // HACK(0x00440390): identical arm
            cursor = array->first;
        for (; cursor != end; ++cursor)
        {
            if (!*cursor)
                goto fillSlot;
        }
    }

append:
    cursor = array->last;
    if (cursor < array->limit)
    {
        array->last = cursor + 1;
        if (cursor)
        {
        fillSlot:
            *cursor = entry;
        }
    }
    else
    {
        array->FUN_00440280(cursor, value);
    }
}
