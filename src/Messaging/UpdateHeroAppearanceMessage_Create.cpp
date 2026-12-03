// The original translation unit of the object 0x00777FC0..0x00778040 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "UpdateHeroAppearanceMessage.h"
#include "ECBase/ECString.h"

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

// From src/Messaging/0x00777FC0_UpdateHeroAppearanceMessage_Create.cpp
// FUNCTION: 0x00777FC0
void *UpdateHeroAppearanceMessage::Create()
{
    return new UpdateHeroAppearanceMessage();
}
