#pragma once
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
class SetSoundSetMessage : public Messages::GameMessage
{
  public:
    std::wstring name;
    SetSoundSetMessage();
    SetSoundSetMessage(const SetSoundSetMessage &other);
    virtual void *GetName();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual ~SetSoundSetMessage()
    {
    }
    virtual void Read(void *stream);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
