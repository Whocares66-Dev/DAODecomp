#include "AnimBase.h"
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00A5E150
int AnimBase::FindTreeIndex(const ECBase::ECString& name)
{
    ECBase::ECString s(name);
    bool found = s.EndsWithNoCase(L".anb", 4);
    if (found) {
        s.FUN_004C3F90(s.size() - 4);
    }
    Multithreading::ScopedLock lock(&mutex, true);
    return treeNames.VectorIndexOf(s);
}
