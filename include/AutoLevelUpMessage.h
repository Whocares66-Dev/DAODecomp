#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }

class AutoLevelUpMessage : public Messages::GameMessage
{
  public:
    AutoLevelUpMessage(int value);
    AutoLevelUpMessage() : value(0)
    {
    }
    static Messages::Message *Create();
    virtual void Read(Messages::DataStream *stream); // slot 5, 0x007749C0 (folded:
                                     // Messages::Message::Read_UInt)
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);
    virtual void vf20(int, int, int, int);
    virtual void vf24(int, int);
    virtual void vf28(int);
    virtual Messages::ClassInfo *GetType() const;
    struct GetType
    {
        static int s_guard;
    };
    virtual Messages::Message *Clone();
    virtual void InitType();
    static Messages::ClassInfo s_classInfo;
    unsigned int value;
};
