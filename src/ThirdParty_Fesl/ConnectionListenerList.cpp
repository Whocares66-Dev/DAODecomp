// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/ListenerList.h"

// Dispatches a callback to live entries and the extra entry.
// FUNCTION: 0x00433210
void Fesl::ListenerList::Notify(Callback callback)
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
unsigned Fesl::ListenerList::GetCount() const
{
    unsigned count = 0;
    for (void **entry = entries.first; entry != entries.last; ++entry)
        ++count;
    return count;
}
