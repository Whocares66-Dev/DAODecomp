#pragma once
#include "Messages/GameMessage.h"
class PerformUseObjectMessage : public Messages::GameMessage
{
  public:
    PerformUseObjectMessage() : Messages::GameMessage()
    {
        field4 = 0;
        field8 = 0;
        fieldC = 0;
    }
    PerformUseObjectMessage(const PerformUseObjectMessage &other);
    static void *Create();
    virtual void *GetType();
    virtual void *Clone();
    virtual void InitType();
    virtual void Read(void *stream);
    virtual void *GetName();
    virtual void vf1C(); // slot 7, Stub::NoOp_8 0x00738C90
    virtual void vf20(); // slot 8, Graphics::GraphicsDriver::GetClearColor 0x0041D430 (folded)
    virtual void vf24(); // slot 9, Stub::NoOp_8
    virtual void vf28(); // slot 10, Stub::NoOp_4; vftable 0x00B1E544 has 11 slots
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
    int fieldC;
    struct GetType
    {
        static unsigned int s_guard;
    };
};
