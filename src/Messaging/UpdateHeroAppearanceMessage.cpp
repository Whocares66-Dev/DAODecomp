// The original translation unit of the object 0x007343E0..0x0077C730 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UpdateHeroAppearanceMessage.h"
#include "ECBase/ECString.h"
#include "ImportHeroMessage.h"
#include "Messages/DataStream.h"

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
    return &s_classInfo;
}

// From src/Messaging/0x00734420_ImportHeroMessage_GetType.cpp
// FUNCTION: 0x00734420
void *ImportHeroMessage::GetType()
{
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0)
    {
        ImportHeroMessage::GetType::s_guard = ImportHeroMessage::GetType::s_guard | 1;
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
    ((Messages::DataStream *)stream)->ReadInt32(&this->heroIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->saveIndex);
    ((Messages::DataStream *)stream)->ReadUInt32(&this->refreshSaveList);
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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void UpdateHeroAppearanceMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UpdateHeroAppearanceMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void UpdateHeroAppearanceMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void UpdateHeroAppearanceMessage::vf20(int, int, int, int)
{
}
