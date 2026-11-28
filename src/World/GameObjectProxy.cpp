#include "EC/GameObjectProxy.h"
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

namespace EC
{
void Reg(WDObject *);
}

namespace ECBase
{
}

namespace EC
{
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

// From src/World/0x004EBA50_EC_GameObjectProxy_GameObjectProxy.cpp
// FUNCTION: 0x004EBA50
EC::GameObjectProxy::GameObjectProxy(int id) : WDObject(id)
{
    unkC = 0;
}

EC::WDObject::WDObject(int id_)
{
    refCount = 1;
    objectId = id_;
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
