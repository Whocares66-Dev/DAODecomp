#include "EC/WDObject.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

namespace ECBase
{
}

// From src/World/0x004EB9F0_EC_WDObject_WDObject.cpp
// FUNCTION: 0x004EB9F0
EC::WDObject::WDObject(int id)
{
    refCount = 1;
    objectId = id;
}

// From src/World/0x004EBA10_EC_WDObject_WDObject.cpp
// FUNCTION: 0x004EBA10
EC::WDObject::~WDObject()
{
}

// From src/World/0x004EBA20_EC_WDObject_DecrementRefCount.cpp
// FUNCTION: 0x004EBA20
void EC::WDObject::DecrementRefCount()
{
    if ((unsigned)refCount > 0u)
        refCount = refCount - 1;
}

// From src/World/0x004EBA30_EC_WDObject_GetTypeName.cpp
// FUNCTION: 0x004EBA30
void EC::WDObject::GetTypeName(void *outString)
{
    ((ECBase::ECString *)outString)->Assign(L"Unknown Type");
}

// From src/World/0x004EBAB0_EC_WDObject_HasId.cpp
// FUNCTION: 0x004EBAB0
bool EC::WDObject::HasId(int id)
{
    return GetId() == id;
}

// From src/World/0x004EBAD0_EC_WDObject_IsIdLessThan.cpp
// FUNCTION: 0x004EBAD0
bool EC::WDObject::IsIdLessThan(void *other)
{
    unsigned otherKey = ((WDObject *)other)->GetId();
    unsigned myKey = GetId();
    return myKey < otherKey;
}
