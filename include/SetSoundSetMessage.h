#pragma once
#include "ECBase/ECString.h"
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
class SetSoundSetMessage : public Messages::GameMessage
{
  public:
    ECBase::ECString name;
    SetSoundSetMessage();
    SetSoundSetMessage(const SetSoundSetMessage &other);
    virtual void *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual void *GetType() const;
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    static void *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
