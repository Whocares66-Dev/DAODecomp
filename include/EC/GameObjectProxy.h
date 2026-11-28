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
    virtual void vf1C();
    virtual void GetTypeName(void *outString);
    TypedObject *unkC;
};
} // namespace EC

// Compatibility names used by the existing WDObject constructor.
#define refs unk8
#define id unk4
