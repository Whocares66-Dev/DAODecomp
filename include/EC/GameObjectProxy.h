#pragma once
#include "EC/WDObject.h"
#pragma auto_inline(off)

namespace EC
{
class TypedObject;

class GameObjectProxy : public WDObject
{
  public:
    GameObjectProxy(int id);
    virtual ~GameObjectProxy();
    virtual GameObjectProxy *vf1C();
    virtual void GetTypeName(ECBase::ECString *outString);
    void SetObject(void *obj);
    TypedObject *unkC;
};
} // namespace EC
