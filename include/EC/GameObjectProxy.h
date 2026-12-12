#pragma once
#include "EC/WDObject.h"

class CGameObject;

namespace EC
{
class GameObjectProxy : public WDObject
{
  public:
    GameObjectProxy(int id);
    virtual ~GameObjectProxy();
    virtual GameObjectProxy *AsGameObjectProxy();
    virtual void GetTypeName(ECBase::ECString *outString);
    void SetObject(CGameObject *obj);
    CGameObject *GetObject() const;
    CGameObject *object; // +0xC
};
} // namespace EC
