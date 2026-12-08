#pragma once
// sizeof 0x44 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include <stddef.h>
#include "ScriptVariableNames.h"

class NameEntryPool
{
  public:
    void ReleaseAllEntries();                          // 0x004E79D0
    void ReleaseEntry(ScriptVariableNames::Entry **p); // 0x004E78B0
    explicit NameEntryPool(unsigned int count);        // 0x004E8350
    ~NameEntryPool();                                  // 0x004E7A20
    unsigned char Grow(unsigned int n);                // 0x004E8060
    ScriptVariableNames::Entry *Allocate();                                  // 0x004E8110
    ScriptVariableNames::Entry *AllocateEntry();       // 0x004E83E0

    ECBase::ECDynArray<void *> blocks;                      // +0x0
    ECBase::ECDynArray<ScriptVariableNames::Entry *> slots; // +0x10 structs.csv
    unsigned int inUse;                                     // +0x20 structs.csv
    Multithreading::Mutex mutex;                            // +0x24
};
