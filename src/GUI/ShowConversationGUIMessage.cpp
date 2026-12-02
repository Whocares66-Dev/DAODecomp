#include "GUI/ShowConversationGUIMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo GUI::ShowConversationGUIMessage::s_classInfo = {-1, 0};
unsigned int GUI::ShowConversationGUIMessage::GetType::s_guard;

// From src/GUI/0x00607140_GUI_ShowConversationGUIMessage_Create.cpp
// FUNCTION: 0x00607140
Messages::Message *GUI::ShowConversationGUIMessage::Create()
{
    return new ShowConversationGUIMessage();
}

// From src/GUI/0x00608830_GUI_ShowConversationGUIMessage_GetType.cpp
// FUNCTION: 0x00608830
void *GUI::ShowConversationGUIMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608860_GUI_ShowConversationGUIMessage_Clone.cpp
// FUNCTION: 0x00608860
void *GUI::ShowConversationGUIMessage::Clone()
{
    return new ShowConversationGUIMessage(*this);
}

// From src/GUI/0x006088D0_GUI_ShowConversationGUIMessage_InitType.cpp
// FUNCTION: 0x006088D0
void GUI::ShowConversationGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x006088F0_GUI_ShowConversationGUIMessage_GetName.cpp
// FUNCTION: 0x006088F0
void *GUI::ShowConversationGUIMessage::GetName()
{
    static ECBase::ECString s_name(L"ShowConversationGUIMessage");
    return &s_name;
}
