#pragma once
#include "Messages/GameMessage.h"
namespace Messages { struct ClassInfo; }
class PerformUseObjectMessage : public Messages::GameMessage
{
  public:
    PerformUseObjectMessage() : Messages::GameMessage()
    {
        actorId = 0;
        targetId = 0;
        actionType = 0;
    }
    static Messages::Message *Create();
    virtual Messages::ClassInfo *GetType() const;
    virtual Messages::Message *Clone();
    virtual void InitType();
    virtual void Read(Messages::DataStream *stream);
    virtual ECBase::ECString *GetName();
    virtual void vf1C(int, int);           // slot 7, Stub::NoOp_8 0x00738C90
    virtual void vf20(int, int, int, int); // slot 8, Graphics::GraphicsDriver::GetClearColor 0x0041D430 (folded)
    virtual void vf24(int, int);           // slot 9, Stub::NoOp_8
    virtual void vf28(int);                // slot 10, Stub::NoOp_4; vftable 0x00B1E544 has 11 slots
    static Messages::ClassInfo s_classInfo;
    unsigned int actorId;
    unsigned int targetId;
    int actionType;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
