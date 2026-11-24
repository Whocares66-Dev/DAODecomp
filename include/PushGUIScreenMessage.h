#pragma once
#include "Messages/GameMessage.h"
#include <xstring>

class PushGUIScreenMessage : public Messages::GameMessage {
public:
    PushGUIScreenMessage();
    PushGUIScreenMessage(const std::wstring&);
    PushGUIScreenMessage(const PushGUIScreenMessage&);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~PushGUIScreenMessage();
    virtual void Read(void*);
    virtual void* GetName();
    virtual void vf1C();
    virtual void GetClearColor();
    virtual void vf24();
    virtual void vf28();
    static Messages::ClassInfo s_classInfo;
    static void* Create();
    struct GetType { static unsigned int s_guard; };
    std::wstring name;
};
