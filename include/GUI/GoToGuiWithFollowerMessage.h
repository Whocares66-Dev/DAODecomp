#pragma once
#include "Messages/Message.h"
#include <xstring>
namespace GUI {
class GoToGuiWithFollowerMessage : public Messages::Message {
public:
    GoToGuiWithFollowerMessage();
    GoToGuiWithFollowerMessage(const GoToGuiWithFollowerMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void vf0C();
    virtual ~GoToGuiWithFollowerMessage();
    virtual void Read(void* stream);
    virtual void* GetName();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring name;
    int unk20;
    static void* Create();
};
}
