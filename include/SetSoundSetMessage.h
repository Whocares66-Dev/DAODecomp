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
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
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
