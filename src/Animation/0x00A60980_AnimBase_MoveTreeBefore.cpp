#include "AnimBase.h"
#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)

__forceinline void StripAnb(ECBase::ECString& s)
{
    char has = s.EndsWithNoCase(L".anb", 4);
    if (has) s.FUN_004C3F90(s.size() - 4);
}

// FUNCTION: 0x00A60980
void AnimBase::MoveTreeBefore(void* treeName, void* beforeName)
{
    ECBase::ECString treeCopy(*(const ECBase::ECString*)treeName);
    StripAnb(treeCopy);
    ECBase::ECString beforeCopy(*(const ECBase::ECString*)beforeName);
    StripAnb(beforeCopy);
    Multithreading::ScopedLock lock(&mutex, true);
    int from = treeNames.VectorIndexOf(treeCopy);
    int to = treeNames.VectorIndexOf(beforeCopy);
    if (from >= 0 && to >= 0 && to < from) {
        treeNames.RemoveAt(from);
        treeNames.InsertAt(treeCopy, to);
    }
}
