#pragma once
// Provisional abstract FESL interface with vftable 0x00AE5960 (no RTTI): slot 0
// is its scalar deleting destructor 0x00442550, slots 1..19 are _purecall.
// The destructor of UserManagerImpl (0x00443210) installs it before the
// base's 0x00AE1944.
#include "Fesl/FeslUnknown_0041CC30.h"

namespace Fesl
{

class UserInfo;
class UserKey;
struct UserCallback;

// Depth-1 inlining keeps ~UserManager inline while leaving ~ManagerBase (0x0041E4A0) out of line
// in UserManager's scalar deleting destructor (0x00442550) and UserManagerImpl::~UserManagerImpl (0x00443210).
#pragma inline_depth(1)
class UserManager : public ManagerBase
{
  public:
    virtual ~UserManager()
    {
    } // slot 0, 0x00442550 (scalar deleting)
    virtual UserInfo *vf04(UserKey *value, __int64 id, const char *name,
                           float unused) = 0; // slot 1
    virtual UserInfo *vf08(UserKey *value, __int64 id, const char *name,
                           __int64 unused) = 0;                                          // slot 2
    virtual UserInfo *vf0C(UserKey *value, __int64 id, const char *name) = 0;            // slot 3
    virtual void vf10(UserKey *value, UserInfo *entry) = 0;                              // slot 4
    virtual bool vf14(const UserKey *key, const UserInfo *user) = 0;                     // slot 5
    virtual UserInfo *FUN_00442710(__int64 id) = 0;                                      // slot 6
    virtual UserInfo *FUN_00442770(const char *name) = 0;                                // slot 7
    virtual UserInfo *FUN_00442810(const unsigned *key) = 0;                             // slot 8
    virtual UserInfo *FUN_00442890(int value) = 0;                                       // slot 9
    virtual void *GetCurrentUser() = 0;                                                  // slot 10
    virtual char *FUN_004431F0() = 0;                                                    // slot 11
    virtual __int64 vf30() = 0;                                                          // slot 12
    virtual void vf34(__int64 *ids, unsigned count, const char **namespaces,
                      const UserCallback &callback) = 0;                               // slot 13
    virtual void vf38(__int64 *ids, unsigned count, const UserCallback &callback) = 0; // slot 14
    virtual void vf3C(const char **names, unsigned count, const char **namespaces,
                      const UserCallback &callback) = 0;                                     // slot 15
    virtual void vf40(const char **names, unsigned count, const UserCallback &callback) = 0; // slot 16
    virtual void vf44(__int64 *xuids, unsigned count, const UserCallback &callback) = 0;     // slot 17
    virtual void vf48(int a, int b, int c) = 0;                                          // slot 18
    virtual void FUN_00443350(UserInfo **users, unsigned count) = 0;                     // slot 19
};
#pragma inline_depth()

} // namespace Fesl
