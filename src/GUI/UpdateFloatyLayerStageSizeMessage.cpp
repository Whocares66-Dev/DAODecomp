#include "../../include/GUI/UpdateFloatyLayerStageSizeMessage.h"

class Archive {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Serialize(void* p);
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x006074A0_GUI_UpdateFloatyLayerStageSizeMessage_Create.cpp
// FUNCTION: 0x006074A0
GUI::UpdateFloatyLayerStageSizeMessage* GUI::UpdateFloatyLayerStageSizeMessage::Create()
{
    return new UpdateFloatyLayerStageSizeMessage();
}

// From src/GUI/0x00608F50_GUI_UpdateFloatyLayerStageSizeMessage_GetType.cpp
// FUNCTION: 0x00608F50
void* GUI::UpdateFloatyLayerStageSizeMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/GUI/0x00608F80_GUI_UpdateFloatyLayerStageSizeMessage_Clone.cpp
// FUNCTION: 0x00608F80
void* GUI::UpdateFloatyLayerStageSizeMessage::Clone()
{
    return new UpdateFloatyLayerStageSizeMessage(*this);
}

// From src/GUI/0x00608FF0_GUI_UpdateFloatyLayerStageSizeMessage_InitType.cpp
// FUNCTION: 0x00608FF0
void GUI::UpdateFloatyLayerStageSizeMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0) {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/GUI/0x00609010_GUI_UpdateFloatyLayerStageSizeMessage_Read.cpp
// FUNCTION: 0x00609010
void GUI::UpdateFloatyLayerStageSizeMessage::Read(void* ar)
{
    ((Archive*)ar)->Serialize(&this->unk4);
    ((Archive*)ar)->Serialize(&this->unk8);
}

// From src/GUI/0x00609040_GUI_UpdateFloatyLayerStageSizeMessage_GetName.cpp
// FUNCTION: 0x00609040
void* GUI::UpdateFloatyLayerStageSizeMessage::GetName()
{
    static std::wstring s_name(L"UpdateFloatyLayerStageSizeMessage");
    return &s_name;
}
