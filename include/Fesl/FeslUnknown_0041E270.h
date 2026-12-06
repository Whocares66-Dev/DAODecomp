#pragma once

namespace Fesl
{

// Abstract interface at vftable 0x00AE1BA4, restored by 0x0042A090.
class UserInfo
{
  public:
    UserInfo()
    {
    }
    virtual ~UserInfo()
    {
    } // scalar deleting 0x0041E270, emitted where the vftable is (no standalone body)
    virtual const char *GetUnk04() const = 0;
    virtual unsigned __int64 GetUnk88() const = 0;
    virtual unsigned GetUnkAC() const = 0;
    virtual int FUN_00420BA0(int index) const = 0;
    virtual unsigned __int64 GetUnkB0() const = 0;
    virtual unsigned char GetSessionId(unsigned *out) = 0;
    virtual unsigned char FUN_00420B70(unsigned *out) = 0;
};

} // namespace Fesl
