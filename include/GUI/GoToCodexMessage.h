#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace GUI {
// vftable 0x00B02078: slot 5 Read 0x006092D0, slot 6 GetName 0x006092F0.
class GoToCodexMessage : public Messages::Message {
public:
    GoToCodexMessage();
    GoToCodexMessage(const GoToCodexMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual ~GoToCodexMessage();
    virtual void Read(void* ar);
    virtual void* GetName();
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
    std::wstring text;
};
}
