// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00433210.h>
#include <intrin.h>

Fesl::FeslUnknown_00433210::FeslUnknown_00433210()
{
    entries.Reset();
    extraEntry = 0;
    dispatchDepth = 0;
}

// Dispatches a callback to live entries and the extra entry.
// FUNCTION: 0x00433210
void Fesl::FeslUnknown_00433210::FUN_00433210(Callback callback)
{
    void** end = entries.last;
    ++dispatchDepth;
    for (void** entry = entries.first; entry != end; ++entry) {
        if (*entry) {
            callback(*entry);
        }
    }
    if (extraEntry) {
        callback(extraEntry);
    }
    --dispatchDepth;
}

// FUNCTION: 0x00433920 Fesl::FeslUnknown_00433210::`scalar deleting destructor'
__forceinline Fesl::FeslUnknown_00433210::~FeslUnknown_00433210() throw()
{
    _ReadWriteBarrier();
    void** first = entries.first;
    entries.last = first;
    if (first) {
        entries.allocator.Release(first, entries.limit);
    }
}
