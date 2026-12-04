#pragma once
#include "Messages/GameMessage.h"
#include "ECBase/ECString.h"
#include <new>
class RimLoadedMessage : public Messages::GameMessage
{
  public:
    RimLoadedMessage();
    RimLoadedMessage(const RimLoadedMessage &other);
    RimLoadedMessage(const ECBase::ECString &name);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    // A character buffer preserves /GS for callers with a stack message.
    struct NameStorage
    {
        __declspec(align(4)) char storage[0x1c];
        __forceinline NameStorage()
        {
            reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString();
        }
        __forceinline NameStorage(const NameStorage &other)
        {
            reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(
                *reinterpret_cast<const ECBase::ECString *>(other.storage));
        }
        __forceinline NameStorage(const ECBase::ECString &name)
        {
            reinterpret_cast<ECBase::ECString *>(storage)->ECBase::ECString::ECString(name);
        }
        __forceinline ~NameStorage()
        {
            reinterpret_cast<ECBase::ECString *>(storage)->~ECString();
        }
        __forceinline NameStorage &operator=(const NameStorage &other)
        {
            *reinterpret_cast<ECBase::ECString *>(storage) = *reinterpret_cast<const ECBase::ECString *>(other.storage);
            return *this;
        }
    } rimName;
    static void *Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
