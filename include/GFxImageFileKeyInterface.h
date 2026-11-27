#pragma once
#include "GFxResourceKey/KeyInterface.h"
class GFxImageFileKeyInterface : public GFxResourceKey::KeyInterface {
public:
  virtual ~GFxImageFileKeyInterface() {}
  virtual void AddRef(GFxResourceKey::KeyHandle hdata);
  virtual void Release(GFxResourceKey::KeyHandle hdata);
  virtual GFxResourceKey::KeyType
  GetKeyType(GFxResourceKey::KeyHandle hdata) const;
  virtual size_t GetHashCode(GFxResourceKey::KeyHandle hdata) const;
  virtual bool KeyEquals(GFxResourceKey::KeyHandle hdata,
                         const GFxResourceKey &other);
  virtual const char *GetFileURL(GFxResourceKey::KeyHandle hdata) const;
};
