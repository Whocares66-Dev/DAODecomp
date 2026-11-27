#pragma once
#include "GFxResourceKey/KeyInterface.h"
class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface {
public:
  virtual ~GFxMovieDefImplKeyInterface();
  virtual void AddRef(GFxResourceKey::KeyHandle hdata);
  virtual void Release(GFxResourceKey::KeyHandle hdata);
  virtual GFxResourceKey::KeyType
  GetKeyType(GFxResourceKey::KeyHandle hdata) const;
  virtual size_t GetHashCode(GFxResourceKey::KeyHandle hdata) const;
  virtual bool KeyEquals(GFxResourceKey::KeyHandle hdata,
                         const GFxResourceKey &other);
  char FUN_00917E00(int b);
};
