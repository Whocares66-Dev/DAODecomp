#pragma once
#include "GFxResourceKey/KeyInterface.h"

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    virtual ~GFxSystemFontResourceKeyInterface();
    virtual void AddRef(GFxResourceKey::KeyHandle hdata);
    virtual void Release(GFxResourceKey::KeyHandle hdata);
    virtual GFxResourceKey::KeyType GetKeyType(GFxResourceKey::KeyHandle hdata) const;
    virtual size_t GetHashCode(GFxResourceKey::KeyHandle hdata) const;
    virtual bool KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other);
};
