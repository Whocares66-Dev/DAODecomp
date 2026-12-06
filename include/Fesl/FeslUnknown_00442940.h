#pragma once

#include "Fesl/FeslUnknown_00422490.h"
#include <new>

namespace Fesl
{

class UserInfo;

template <class T> class ValuePoolNode : public PoolNode
{
  public:
    virtual __forceinline void *GetValue()
    {
        return storage;
    }
    virtual void SetValue(const void *input)
    {
        new (storage) T();
        if (input)
            *reinterpret_cast<T *>(storage) = *static_cast<const T *>(input);
    }
    virtual void ReleaseValue()
    {
        static_cast<T *>(GetValue())->~T();
    }

  private:
    unsigned char storage[sizeof(T)];
};

struct UserCallbackEntry
{
    typedef void(__cdecl *Dispatch)(UserCallbackEntry *, int, UserInfo **, unsigned);
    typedef void(__cdecl *Plain)(int, UserInfo **, unsigned);
    UserCallbackEntry()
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
    unsigned id;
};

// Node allocated by the FESL free-list pool. The constructor installs
// 0x00AE59D0.
typedef ValuePoolNode<UserCallbackEntry> CallbackPoolNode;

typedef char FeslUnknown_00442940_size[sizeof(CallbackPoolNode) == 0x24 ? 1 : -1];

} // namespace Fesl
