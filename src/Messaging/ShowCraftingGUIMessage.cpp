#include "../../include/ShowCraftingGUIMessage.h"

extern unsigned int DAT_00C1D264;

void* operator_new(unsigned int size);

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/Messaging/0x00606040_ShowCraftingGUIMessage_GetType.cpp
// FUNCTION: 0x00606040
void* ShowCraftingGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00606080_ShowCraftingGUIMessage_InitType.cpp
// FUNCTION: 0x00606080
void* ShowCraftingGUIMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 = DAT_00C1D264 | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.name == (void*)-1 && (DAT_00C1D264 & 1) == 0) {
        DAT_00C1D264 = DAT_00C1D264 | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &Messages::Message::s_classInfo;
}

// From src/Messaging/0x006072E0_ShowCraftingGUIMessage_Create.cpp
// FUNCTION: 0x006072E0
void* ShowCraftingGUIMessage::Create()
{
    ShowCraftingGUIMessage* p = new ShowCraftingGUIMessage();
    return p;
}

// From src/Messaging/0x0060A840_ShowCraftingGUIMessage_Clone.cpp
// FUNCTION: 0x0060A840
void* ShowCraftingGUIMessage::Clone()
{
    ShowCraftingGUIMessage* p = new ShowCraftingGUIMessage(*this);
    return p;
}

// From src/Messaging/0x0060A8B0_ShowCraftingGUIMessage_GetName.cpp
// FUNCTION: 0x0060A8B0
void* ShowCraftingGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowCraftingGUIMessage");
    return &s_name;
}
