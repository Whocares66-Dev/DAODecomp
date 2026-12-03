// The original translation unit of the object 0x0077C640..0x0077C730 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
