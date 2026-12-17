#pragma once
// Provisional FESL container/manager class (no RTTI; allocated as 0x130 bytes
// by 0x00443550, constructed by 0x004430B0, non-deleting destructor 0x00443210;
// vftable 0x00AE59E8 of 21 slots, inherits UserManager at +0). Lowest
// known vftable method: 0x00442710.
#include <stddef.h>
#include "Fesl/FeslAlloc.h"
#include "Fesl/FeslUnknown_004422B0.h"
#include "Fesl/FeslUnknown_00442A80.h"
#include "Fesl/ListenerList.h"
#include "Fesl/FeslUnknown_00442B40.h"
#include "Fesl/UserManager.h"

class ServiceHubImpl;

namespace Fesl
{

class UserInfo;
class TxnPacket;
class UserKey;

class UserManagerImpl : public UserManager
{
  public:
    UserManagerImpl(::ServiceHubImpl *hub); // 0x004430B0
    virtual ~UserManagerImpl();             // slot 0, 0x00443580 (scalar deleting; body
                                            // 0x00443210)
    virtual UserInfo *vf04(UserKey *value, __int64 id, const char *name,
                           float unused); // slot 1, 0x00443B40
    virtual UserInfo *vf08(UserKey *value, __int64 id, const char *name,
                           __int64 unused); // slot 2, 0x00443B00
    virtual UserInfo *vf0C(UserKey *value, __int64 id,
                           const char *name); // slot 3, 0x00443AC0
    virtual void vf10(UserKey *value,
                      UserInfo *entry);                          // slot 4, 0x00443790
    virtual bool vf14(const UserKey *key, const UserInfo *user); // slot 5, 0x004437E0
    virtual UserInfoImpl *FUN_00442710(__int64 id);              // slot 6, 0x00442710
    virtual UserInfo *FUN_00442770(const char *name);            // slot 7, 0x00442770
    virtual UserInfo *FUN_00442810(const unsigned __int64 *key); // slot 8, 0x00442810
    virtual UserInfo *FUN_00442890(int value);                   // slot 9, 0x00442890
    virtual UserInfo *GetCurrentUser()                           // slot 10, 0x004431A0
    {
        return currentUser;
    }
    virtual void vf38(__int64 *ids, unsigned count, const UserCallback &callback) // slot 14, 0x004431B0
    {
        vf34(ids, count, 0, callback);
    }
    virtual void vf40(const char **names, unsigned count, const UserCallback &callback) // slot 16, 0x004431D0
    {
        vf3C(names, count, 0, callback);
    }
    virtual char *GetCurrentUserNuid() // slot 11, 0x004431F0
    {
        return currentUserName;
    }
    virtual __int64 vf30() // slot 12, 0x00443200
    {
        return currentUserId;
    }
    virtual void vf34(__int64 *ids, unsigned count, const char **namespaces,
                      const UserCallback &callback); // slot 13, 0x00443D00
    virtual void vf3C(const char **names, unsigned count, const char **namespaces,
                      const UserCallback &callback);                                 // slot 15, 0x00443E60
    virtual void vf44(__int64 *xuids, unsigned count, const UserCallback &callback); // slot 17, 0x00443C70
    virtual void vf48(int a, int b, int c)                                           // slot 18, 0x0048D0A0
    {
    }
    virtual void FUN_00443350(UserInfo **users,
                              unsigned count); // slot 19, 0x00443350
    virtual void FUN_004435B0(UserKey *key,
                              TempIdSet *out); // slot 20, 0x004435B0

    void SetCurrentUser(const char *source, unsigned __int64 id); // 0x00442580
    void UpdateUserInfo(UserKey *value, __int64 id,
                        const char *name); // 0x004437C0
    void FUN_004432C0(UserKey *value,
                      UserInfo *entry); // 0x004432C0
    UserInfoImpl *FUN_00443630(UserKey *value, __int64 id,
                               const char *name); // 0x00443630

    void HandleNuLookupUserInfoResponse(TxnPacket *response, int unused); // 0x004438B0
    void FUN_00443B80(TxnPacket *request, const UserCallback &callback);  // 0x00443B80

    static void *operator new(size_t size)
    {
        return FUN_0041E210(size);
    }

    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    UserRecordList entries;     // +0x04
    UserInfo *currentUser;      // +0x30
    char currentUserName[0x84]; // +0x34
    __int64 currentUserId;      // +0xB8
    ListenerList listeners;     // +0xC0
    UserCallbackList callbacks; // +0x100
};

} // namespace Fesl

::Fesl::UserManagerImpl *FUN_00443550(::ServiceHubImpl *);
