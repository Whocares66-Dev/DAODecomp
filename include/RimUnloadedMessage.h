#pragma once
#include "RimLoadedMessage.h"
class RimUnloadedMessage : public Messages::GameMessage
{
  public:
    static void *Create();
    RimUnloadedMessage();
    RimUnloadedMessage(const RimUnloadedMessage &);
    RimUnloadedMessage(const ECBase::ECString &);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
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
    } name;
};
