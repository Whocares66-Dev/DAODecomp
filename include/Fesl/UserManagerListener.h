#pragma once

namespace Fesl
{
// The listeners UserManagerImpl keeps at +0xC0 (a ListenerList). 0x00442EE0 tells them through slot 1 when it
// adds a user record (the record, its name list and the count).
class UserManagerListener
{
  public:
    virtual ~UserManagerListener()
    {
    }
    virtual void vf04(void *user, const char **names, int count) = 0;
    virtual void vf08(void *key, void *entries, int count) = 0;
};
} // namespace Fesl
