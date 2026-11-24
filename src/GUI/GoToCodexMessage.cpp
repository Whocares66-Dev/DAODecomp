#include "../../include/GUI/GoToCodexMessage.h"
#include "ECBase/ECString.h"

class Archive {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void Serialize(void* data);
};

// From src/GUI/0x00605990_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00605990
GUI::GoToCodexMessage::GoToCodexMessage()
    : Messages::Message()
{
}

// From src/GUI/0x006059F0_GUI_GoToCodexMessage_GoToCodexMessage.cpp
// FUNCTION: 0x006059F0
GUI::GoToCodexMessage::GoToCodexMessage(const GoToCodexMessage& other)
    : Messages::Message(other), text(other.text)
{
}

// From src/GUI/0x00607590_GUI_GoToCodexMessage_CreateDefault.cpp
// FUNCTION: 0x00607590
void* GUI::GoToCodexMessage::Create()
{
    return new GoToCodexMessage();
}

// From src/GUI/0x00609210_GUI_GoToCodexMessage_GetType.cpp
// FUNCTION: 0x00609210
void* GUI::GoToCodexMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00609240_GUI_GoToCodexMessage_Clone.cpp
// FUNCTION: 0x00609240
void* GUI::GoToCodexMessage::Clone()
{
    return new GoToCodexMessage(*this);
}

// From src/GUI/0x006092B0_GUI_GoToCodexMessage_InitType.cpp
// FUNCTION: 0x006092B0
void GUI::GoToCodexMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006092D0_GUI_GoToCodexMessage_Read.cpp
// FUNCTION: 0x006092D0
void GUI::GoToCodexMessage::Read(void* ar)
{
    static_cast<Archive*>(ar)->Serialize(&text);
}

// From src/GUI/0x006092F0_GUI_GoToCodexMessage_GetName.cpp
// FUNCTION: 0x006092F0
void* GUI::GoToCodexMessage::GetName()
{
    static ECBase::ECString s_name(L"GoToCodexMessage");
    return &s_name;
}
