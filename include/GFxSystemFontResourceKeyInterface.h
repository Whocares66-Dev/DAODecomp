#pragma once
#include "GFxResourceKey/KeyInterface.h"

struct WrappedResourceKey {
  int pad;
  bool FUN_0095EAF0(int value);
};

class GFxSystemFontResourceKeyInterface : public GFxResourceKey::KeyInterface {
public:
  virtual ~GFxSystemFontResourceKeyInterface();
  virtual void AddRef(GFxResourceKey::KeyHandle hdata);
  virtual void Release(GFxResourceKey::KeyHandle hdata);
  virtual GFxResourceKey::KeyType
  GetKeyType(GFxResourceKey::KeyHandle hdata) const;
  virtual size_t GetHashCode(GFxResourceKey::KeyHandle hdata) const;
  virtual bool KeyEquals(GFxResourceKey::KeyHandle hdata,
                         const GFxResourceKey &other);
};
