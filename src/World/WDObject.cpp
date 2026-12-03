// The original translation unit of the object 0x004EB9F0..0x004EBB40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EC/WDObject.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)
#include "EC/GameObjectProxy.h"

namespace EC
{
void Reg(WDObject *);

class TypedObject
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void GetTypeName(void *outString);
};

} // namespace EC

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

// From src/World/0x004EBA50_EC_GameObjectProxy_GameObjectProxy.cpp
// FUNCTION: 0x004EBA50
EC::GameObjectProxy::GameObjectProxy(int id) : WDObject(id)
{
    unkC = 0;
}

// From src/World/0x004EBA70_EC_GameObjectProxy_GameObjectProxy.cpp
// FUNCTION: 0x004EBA70
EC::GameObjectProxy::~GameObjectProxy()
{
}

// From src/World/0x004EBA80_EC_GameObjectProxy_GetTypeName.cpp
// FUNCTION: 0x004EBA80
void EC::GameObjectProxy::GetTypeName(void *outString)
{
    if (unkC != 0)
    {
        unkC->GetTypeName(outString);
        return;
    }
    ((ECBase::ECString *)outString)->Assign(L"No Game Object on Proxy");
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

// FUNCTION: 0x00837BF0
void EC::WDObject::SetId(unsigned int id)
{
    objectId = id;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
EC::GameObjectProxy *EC::GameObjectProxy::vf1C()
{
    return this;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EC::WDObject *EC::WDObject::vf1C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int EC::WDObject::vf20()
{
    return 0;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::WDObject::vf00()
{
}

// folded in the exe with Stub::GetDword_0x8 (0x007B51E0)
unsigned int EC::WDObject::GetRefCount()
{
    return refCount;
}

// folded in the exe with Stub::GetDword_0x4 (0x00A222A0)
unsigned int EC::WDObject::GetId()
{
    return objectId;
}

// folded in the exe with Stub::IncrementDword_0x8 (0x007268B0)
void EC::WDObject::IncrementRefCount()
{
    ++refCount;
}

// folded in the exe with Stub::SetDword_0xC (0x00423ED0)
void EC::GameObjectProxy::SetObject(void *obj)
{
    unkC = static_cast<TypedObject *>(obj);
}
