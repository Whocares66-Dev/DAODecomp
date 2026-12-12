// The original translation unit of the object 0x004EB9F0..0x004EBB40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/WorldPCH.h"
#include "EC/WDObject.h"
#include "CGameObject.h"
#include "EC/GameObjectProxy.h"
#include "ECBase/ECString.h"

// FUNCTION: 0x004EB9F0
EC::WDObject::WDObject(int id)
{
    refCount = 1;
    objectId = id;
}

// FUNCTION: 0x004EBA10
EC::WDObject::~WDObject()
{
}

// FUNCTION: 0x004EBA20
void EC::WDObject::DecrementRefCount()
{
    if ((unsigned)refCount > 0u)
        refCount = refCount - 1;
}

// FUNCTION: 0x004EBA30
void EC::WDObject::GetTypeName(ECBase::ECString *outString)
{
    outString->Assign(L"Unknown Type");
}

// FUNCTION: 0x004EBA50
EC::GameObjectProxy::GameObjectProxy(int id) : WDObject(id)
{
    object = 0;
}

// FUNCTION: 0x004EBA70
EC::GameObjectProxy::~GameObjectProxy()
{
}

// FUNCTION: 0x004EBA80
void EC::GameObjectProxy::GetTypeName(ECBase::ECString *outString)
{
    if (object != 0)
    {
        object->GetDebugString(outString);
        return;
    }
    outString->Assign(L"No Game Object on Proxy");
}

// FUNCTION: 0x004EBAB0
bool EC::WDObject::HasId(int id)
{
    return GetId() == id;
}

// FUNCTION: 0x004EBAD0
bool EC::WDObject::IsIdLessThan(WDObject *other)
{
    unsigned otherKey = other->GetId();
    unsigned myKey = GetId();
    return myKey < otherKey;
}

// FUNCTION: 0x004EBB00 EC::WDObject::`scalar deleting destructor'
// FUNCTION: 0x004EBB20 EC::GameObjectProxy::`scalar deleting destructor'

// SetId shares this body with both PhysX report setters.
// FUNCTION: 0x00837BF0
void EC::WDObject::SetId(unsigned int id)
{
    objectId = id;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::WDObject::vf00()
{
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
EC::GameObjectProxy *EC::GameObjectProxy::AsGameObjectProxy()
{
    return this;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
EC::GameObjectProxy *EC::WDObject::AsGameObjectProxy()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int EC::WDObject::vf20()
{
    return 0;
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
void EC::GameObjectProxy::SetObject(CGameObject *obj)
{
    object = obj;
}

// Folded with SmartData::Attribute::Get at 0x0053CC40.
CGameObject *EC::GameObjectProxy::GetObject() const
{
    return object;
}
