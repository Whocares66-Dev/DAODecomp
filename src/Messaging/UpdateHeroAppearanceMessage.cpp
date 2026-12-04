// The original translation unit of the object 0x007343E0..0x00734460 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UpdateHeroAppearanceMessage.h"
#include "ECBase/ECString.h"
#include "ImportHeroMessage.h"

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
