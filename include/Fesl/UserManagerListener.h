#pragma once

namespace Fesl
{
class UserKey;
class UserInfo;

// UserManagerImpl notifies listeners at +0xC0 on insertion (0x00443630) and removal
// (0x004432C0). Both calls pass a key, an array of user pointers and its count.
class UserManagerListener
{
  public:
    virtual ~UserManagerListener()
    {
    }
    virtual void vf04(UserKey *key, UserInfo **users, int count) = 0;
    virtual void vf08(UserKey *key, UserInfo **users, int count) = 0;
};
} // namespace Fesl
