#include "SelectScreenshotMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo SelectScreenshotMessage::s_classInfo = {-1, 0};
unsigned int SelectScreenshotMessage::GetType::s_guard;

class Archive
{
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
    virtual void Slot9(void *p);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
};

// From src/Messaging/0x00620B90_SelectScreenshotMessage_Create.cpp
// FUNCTION: 0x00620B90
void *SelectScreenshotMessage::Create()
{
    return new SelectScreenshotMessage();
}

// From src/Messaging/0x006213F0_SelectScreenshotMessage_GetType.cpp
// FUNCTION: 0x006213F0
void *SelectScreenshotMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00621420_SelectScreenshotMessage_Clone.cpp
// FUNCTION: 0x00621420
void *SelectScreenshotMessage::Clone()
{
    return new SelectScreenshotMessage(*this);
}

// From src/Messaging/0x00621490_SelectScreenshotMessage_InitType.cpp
// FUNCTION: 0x00621490
void SelectScreenshotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x006214B0_SelectScreenshotMessage_Read.cpp
// FUNCTION: 0x006214B0
void SelectScreenshotMessage::Read(void *stream)
{
    Archive *s = (Archive *)stream;
    s->Slot9(&this->screenshotIndex);
    s->Slot13(&this->isSelected);
}

// From src/Messaging/0x006214E0_SelectScreenshotMessage_GetName.cpp
// FUNCTION: 0x006214E0
void *SelectScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"SelectScreenshotMessage");
    return &s_name;
}
