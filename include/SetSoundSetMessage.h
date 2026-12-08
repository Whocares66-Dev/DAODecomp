#pragma once
#include "ECBase/ECString.h"
#include "Messages/GameMessage.h"
#include "VC8StringOperations.h"
namespace Messages { struct ClassInfo; }
class SetSoundSetMessage : public Messages::GameMessage
{
  public:
    ECBase::ECString name;
    SetSoundSetMessage();
    SetSoundSetMessage(const SetSoundSetMessage &other);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    static Messages::ClassInfo s_classInfo;
    static Messages::Message *Create();
    struct GetType
    {
        static unsigned int s_guard;
    };
};
