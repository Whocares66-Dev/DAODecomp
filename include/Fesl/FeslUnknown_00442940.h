#pragma once

#include "Fesl/FeslUnknown_00422490.h"
#include <new>

namespace Fesl
{

class UserInfo;

template <class T> class ValuePoolNode : public PoolNode
{
  public:
    typedef T value_type;

    virtual void *GetValue()
    {
        return storage;
    }
    virtual void SetValue(const void *input)
    {
        T *value = static_cast<T *>(ValuePoolNode::GetValue());
        new (value) T();
        if (input)
            *value = *static_cast<const T *>(input);
    }
    virtual void ReleaseValue()
    {
        static_cast<T *>(GetValue())->~T();
    }

  private:
    unsigned char storage[sizeof(T)];
};

struct UserCallback
{
    typedef void(__cdecl *Dispatch)(UserCallback *, int, UserInfo **, unsigned);
    typedef void(__cdecl *Plain)(int, UserInfo **, unsigned);
    UserCallback()
    {
        dispatch = 0;
        receiver = 0;
        plain = 0;
        word3 = 0;
        word4 = 0;
        word5 = 0;
    }
    Dispatch dispatch;
    void *receiver;
    union {
        Plain plain;
        void(__thiscall *method)(void *, int, UserInfo **, unsigned);
    };
    unsigned word3, word4, word5;
};

struct UserCallbackEntry
{
    UserCallback callback; // +0x00
    unsigned id;           // +0x18
};

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59D0.
typedef ValuePoolNode<UserCallbackEntry> CallbackPoolNode;

} // namespace Fesl
