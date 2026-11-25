#pragma once
#include "Messages/GameMessage.h"
class PerformUseObjectMessage : public Messages::GameMessage {
public:
    PerformUseObjectMessage() : Messages::GameMessage() { field4 = 0; field8 = 0; fieldC = 0; }
    PerformUseObjectMessage(const PerformUseObjectMessage& other);
    static void* Create();
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* stream);
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
    int field4;
    int field8;
    int fieldC;
    struct GetType { static unsigned int s_guard; };
};


