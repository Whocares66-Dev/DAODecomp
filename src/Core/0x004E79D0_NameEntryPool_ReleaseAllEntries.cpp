#include "ScriptVariableNames/Entry.h"  // verified class header (tools/adopt.py)

class NameEntryPool {
public:
    char pad0[0x10];
    ECBase::ECDynArray<ScriptVariableNames::Entry*> slots;
    unsigned int inUse;
    char mutex[0x20];
    void ReleaseEntry(ScriptVariableNames::Entry** p);
    void ReleaseAllEntries();
};

// FUNCTION: 0x004E79D0
void NameEntryPool::ReleaseAllEntries()
{
    unsigned int i = 0;
    if (inUse > 0) {
        do {
            ReleaseEntry(&slots[i]);
            ++i;
        } while (i < inUse);
    }
    inUse = 0;
}
