#pragma once

#include "Fesl/FeslUnknown_0041E270.h"

namespace Fesl
{

// Constructed by 0x00425500 with vftable 0x00AE36D4.
class UserInfoImpl : public UserInfo
{
  public:
    UserInfoImpl();                             // 0x00425500
    virtual ~UserInfoImpl();                    // 0x0042A090 (scalar deleting)
    virtual const char *GetUnk04() const;       // 0x006EF100
    virtual unsigned __int64 GetUserId() const; // 0x00425560
    // Slot 3 folds with a FESL root getter at 0x0042F980.
    virtual unsigned GetUnkAC() const;
    virtual int FUN_00420BA0(int index) const;                  // 0x00420BA0
    virtual unsigned __int64 GetUnkB0() const;                  // 0x00425570
    virtual unsigned char GetExternalId(unsigned __int64 *out); // 0x00420B40
    virtual unsigned char FUN_00420B70(unsigned *out);          // 0x00420B70

    void SetMasterUserId(__int64 id); // 0x00420B10

    void SetNameAndId(const char *source, __int64 id); // 0x004255D0

  private:
    struct Data
    {
        unsigned char bytes[36];
    };

    char name[0x80];
    unsigned __int64 userId;
    __int64 masterUserId;
    int sequenceId;
    unsigned char flags[12];
    bool flagA8;
    unsigned __int64 externalId;
    unsigned char hasExternalId;
    Data data;
    bool active;
};

} // namespace Fesl
