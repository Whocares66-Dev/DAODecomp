#include "TakeScreenshotMessage.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"

Messages::ClassInfo TakeScreenshotMessage::s_classInfo = {-1, 0};
unsigned int TakeScreenshotMessage::GetType::s_guard;

namespace
{
class Archive
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5(void *p);
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13(void *p);
};
} // namespace

// From src/Messaging/0x00650CE0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650CE0
TakeScreenshotMessage::TakeScreenshotMessage() : Messages::GameMessage(), hideInterface(false)
{
}

// From src/Messaging/0x00650D60_TakeScreenshotMessage_GetType.cpp
// FUNCTION: 0x00650D60
void *TakeScreenshotMessage::GetType()
{
    if ((TakeScreenshotMessage::GetType::s_guard & 1) == 0)
    {
        TakeScreenshotMessage::GetType::s_guard = TakeScreenshotMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x00650DA0_TakeScreenshotMessage_InitType.cpp
// FUNCTION: 0x00650DA0
void TakeScreenshotMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x00650E00_TakeScreenshotMessage_Read.cpp
// FUNCTION: 0x00650E00
void TakeScreenshotMessage::Read(void *stream)
{
    ((Archive *)stream)->Slot13(&this->hideInterface);
    ((Archive *)stream)->Slot5(&this->title);
    ((Archive *)stream)->Slot5(&this->description);
    ((Archive *)stream)->Slot5(&this->screenshotType);
    ((Archive *)stream)->Slot5(&this->storyEventIdText);
}

// From
// src/Messaging/0x00650E50_TakeScreenshotMessage_TakeScreenshotMessage_constTakeScreenshotMessage.cpp
// FUNCTION: 0x00650E50
TakeScreenshotMessage::TakeScreenshotMessage(const TakeScreenshotMessage &other)
    : Messages::GameMessage(other), hideInterface(other.hideInterface), title(other.title),
      description(other.description), screenshotType(other.screenshotType), storyEventIdText(other.storyEventIdText)
{
}

// The original destructor omits the derived vftable store.
class __declspec(novtable) TakeScreenshotMessage;

// From src/Messaging/0x00650EF0_TakeScreenshotMessage_TakeScreenshotMessage.cpp
// FUNCTION: 0x00650EF0
TakeScreenshotMessage::~TakeScreenshotMessage()
{
}

// From src/Messaging/0x00658C50_TakeScreenshotMessage_Clone.cpp
// FUNCTION: 0x00658C50
void *TakeScreenshotMessage::Clone()
{
    return new TakeScreenshotMessage(*this);
}

// From src/Messaging/0x00658EB0_TakeScreenshotMessage_GetName.cpp
// FUNCTION: 0x00658EB0
void *TakeScreenshotMessage::GetName()
{
    static ECBase::ECString s_name(L"TakeScreenshotMessage");
    return &s_name;
}

// From src/Messaging/0x00779470_TakeScreenshotMessage_Create.cpp
// FUNCTION: 0x00779470
void *TakeScreenshotMessage::Create()
{
    return new TakeScreenshotMessage();
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void TakeScreenshotMessage::vf28(int)
{}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void TakeScreenshotMessage::vf0C()
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TakeScreenshotMessage::vf1C(int,int)
{}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void TakeScreenshotMessage::vf24(int,int)
{}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void TakeScreenshotMessage::vf20(int,int,int,int)
{}
