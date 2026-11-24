#pragma once
#include "Messages/Message.h"
#include "VC8StringOperations.h"
namespace GUI {
// vftable 0x00AF6940 (slots 0-5); slot 5 is GoToCodexMessage::Read 0x006092D0, folded.
class SetCursorMessage : public Messages::Message {
public:
    SetCursorMessage();
    SetCursorMessage(const SetCursorMessage& other);
    virtual void* GetType();
    virtual void* Clone();
    virtual void InitType();
    virtual void Read(void* stream);
    std::wstring text;
    static void* Create();
    static Messages::ClassInfo s_classInfo;
    struct GetType { static unsigned int s_guard; };
};
}
