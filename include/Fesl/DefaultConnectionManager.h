#pragma once

#include "Fesl/ConnectionManagerImpl.h"

namespace Fesl
{
// 0x00435AA0 allocates 0xA8 bytes and installs vftable 0x00AE53F0.
class DefaultConnectionManager : public ConnectionManagerImpl
{
  public:
    DefaultConnectionManager();
    virtual ~DefaultConnectionManager() // 0x00434D60 (scalar deleting)
    {
    }
    virtual void RegisterStates(); // 0x00432E20
    virtual int vf36();            // 0x00431F10
    virtual void vf37();           // 0x00431F40
    virtual void vf42();
    virtual void vf43();
};
typedef char ConnectionImplSize[sizeof(DefaultConnectionManager) == 0xA8 ? 1 : -1];
} // namespace Fesl
