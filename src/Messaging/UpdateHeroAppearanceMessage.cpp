#include "UpdateHeroAppearanceMessage.h"
#include "ECBase/ECString.h"

Messages::ClassInfo UpdateHeroAppearanceMessage::s_classInfo = {-1, 0};
int UpdateHeroAppearanceMessage::GetType::s_guard;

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
    virtual void Slot8(void *p);
    virtual void Slot9(void *p);
};

// From src/Messaging/0x007343E0_UpdateHeroAppearanceMessage_GetType.cpp
// FUNCTION: 0x007343E0
void *UpdateHeroAppearanceMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x007734F0_UpdateHeroAppearanceMessage_InitType.cpp
// FUNCTION: 0x007734F0
void UpdateHeroAppearanceMessage::InitType()
{
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0)
    {
        UpdateHeroAppearanceMessage::GetType::s_guard = UpdateHeroAppearanceMessage::GetType::s_guard | 1;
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

// From src/Messaging/0x00773550_UpdateHeroAppearanceMessage_Read.cpp
// FUNCTION: 0x00773550
void UpdateHeroAppearanceMessage::Read(void *stream)
{
    ((Archive *)stream)->Slot9(&this->heroIndex);
    ((Archive *)stream)->Slot8(&this->saveIndex);
    ((Archive *)stream)->Slot8(&this->refreshSaveList);
}

// From src/Messaging/0x00777FC0_UpdateHeroAppearanceMessage_Create.cpp
// FUNCTION: 0x00777FC0
void *UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
}

// From src/Messaging/0x0077C640_UpdateHeroAppearanceMessage_Clone.cpp
// FUNCTION: 0x0077C640
void *UpdateHeroAppearanceMessage::Clone()
{
    return new UpdateHeroAppearanceMessage(*this);
}

// From src/Messaging/0x0077C6C0_UpdateHeroAppearanceMessage_GetName.cpp
// FUNCTION: 0x0077C6C0
void *UpdateHeroAppearanceMessage::GetName()
{
    static ECBase::ECString s_name(L"UpdateHeroAppearanceMessage");
    return &s_name;
}
