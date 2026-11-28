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
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~RimUnloadedMessage()
    {
    }
    virtual void Read(void *);
    struct GetType
    {
        static unsigned int s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    struct NameStorage
    {
        __declspec(align(4)) char storage[0x1c];
        NameStorage();
        NameStorage(const NameStorage &);
        NameStorage(const ECBase::ECString &);
        ~NameStorage();
    } name;
};
