#include "../../include/GUI/ShowInventoryGUIMessage.h"

namespace Messages {
extern int s_classInfo[1];
}

struct ClassInfoStub {
    void *parent;
};

extern unsigned int DAT_00C33238;

extern ClassInfoStub DAT_00BFB4E0;

extern ClassInfoStub DAT_00BF0C2C;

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
    virtual void Slot8(void* p);
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void* p);
};

namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
};
}

// From src/GUI/0x00606FA0_GUI_ShowInventoryGUIMessage_Create.cpp
// FUNCTION: 0x00606FA0
void* GUI::ShowInventoryGUIMessage::Create()
{
    GUI::ShowInventoryGUIMessage* p = new GUI::ShowInventoryGUIMessage();
    return p;
}

// From src/GUI/0x00608320_GUI_ShowInventoryGUIMessage_GetType.cpp
// FUNCTION: 0x00608320
void * GUI::ShowInventoryGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        GUI::ShowInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &GUI::ShowInventoryGUIMessage::s_classInfo;
}

// From src/GUI/0x00608350_GUI_ShowInventoryGUIMessage_Clone.cpp
// FUNCTION: 0x00608350
void * GUI::ShowInventoryGUIMessage::Clone()
{
    return new GUI::ShowInventoryGUIMessage(*this);
}

// From src/GUI/0x006083D0_GUI_ShowInventoryGUIMessage_InitType.cpp
// FUNCTION: 0x006083D0
void * GUI::ShowInventoryGUIMessage::InitType()
{
    if ((DAT_00C33238 & 1) == 0) {
        DAT_00C33238 = DAT_00C33238 | 1;
        DAT_00BFB4E0.parent = &DAT_00BF0C2C;
    }
    return (void *)0x1;
}

// From src/GUI/0x006083F0_GUI_ShowInventoryGUIMessage_Read.cpp
// FUNCTION: 0x006083F0
void GUI::ShowInventoryGUIMessage::Read(void* ar)
{
    ((Archive*)ar)->Slot13(&this->unk4);
    ((Archive*)ar)->Slot8(&this->unk8);
    ((Archive*)ar)->Slot13(&this->unkC);
}

// From src/GUI/0x00608430_GUI_ShowInventoryGUIMessage_GetName.cpp
// FUNCTION: 0x00608430
void * GUI::ShowInventoryGUIMessage::GetName()
{
    static std::wstring s_name(L"ShowInventoryGUIMessage");
    return &s_name;
}
