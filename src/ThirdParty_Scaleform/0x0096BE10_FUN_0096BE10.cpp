#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GFxSpriteResource : public GFxResource {
public:
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
};

class GFxSpriteDef {
public:
    int pad0[4];
    GFxResource* unk10;
    void FUN_0096BE10();
};

// FUNCTION: 0x0096BE10
// Forwards to the object's virtual function at slot 0x38.
void GFxSpriteDef::FUN_0096BE10() {
    static_cast<GFxSpriteResource*>(unk10)->Slot38();
}
