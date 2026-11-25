#include "CCObject.h"

// FUNCTION: 0x006983D0
void CCObject::RemoveAttachedObject(unsigned int objectId)
{
    ECBase::ECDynArray<unsigned int>* ids = &attachedIds;
    unsigned int* p = ids->RawFirst();
    unsigned int n = 0;
    if (p)
        n = ids->RawLast() - p;
    if (n)
        ids->RemoveValue(objectId);
}
