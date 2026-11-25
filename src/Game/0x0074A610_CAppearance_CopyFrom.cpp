#include "ResourceHandle.h"  // verified class header (tools/adopt.py)

struct ScriptBackend {
    float ForScript_GetCreatureGoreLevel();
};

class Stub {
public:
    void SetDword_0x10(int value);
    void SetDword_0x28(int value);
    void SetDword_0x30(unsigned int value);
    static void __stdcall SetDword_0x54(unsigned int value);
    static void __stdcall SetDword_0x20(unsigned int value);
    static void __stdcall SetDword_0x1C(unsigned int value);
    static void __stdcall SetByte_0x18(unsigned char value);
    static void __stdcall SetDword_0x2c(void* value);
};

#include "CAppearance.h"


static unsigned int g_stubSink;
__declspec(noinline) void Stub::SetDword_0x10(int value) { g_stubSink = value; }
__declspec(noinline) void Stub::SetDword_0x28(int value) { g_stubSink = value; }
__declspec(noinline) void Stub::SetDword_0x30(unsigned int value) { g_stubSink = value; }
__declspec(noinline) void CAppearance::SetOriginalType(unsigned short type) { originalAppearanceType = type; }
__declspec(noinline) void CAppearance::SetGender(unsigned char g) { gender = g; }
__declspec(noinline) void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem) { slotBaseItem[slot] = baseItem; }
__declspec(noinline) void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation) { slotVariation[slot] = variation; }
__declspec(noinline) void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value) { slotHeraldry[slot] = value; }
__declspec(noinline) void CAppearance::SetSlotMaterialType(unsigned char slot, int value) { slotMaterialType[slot] = value; }
__declspec(noinline) void CAppearance::SetSlotTintOverride(unsigned char slot, int value) { slotTintOverride[slot] = value; }

// FUNCTION: 0x0074A610
void CAppearance::CopyFrom(CAppearance* src)
{
    unsigned char slot;
    CAppearance* s = src;
    SizeFromAprBase(src->appearanceType);
    SetOriginalType(src->originalAppearanceType);
    SetGender(src->gender);
    Stub::SetDword_0x54(src->dw54);
    SetGore(src->ForScript_GetCreatureGoreLevel());
    ((Stub*)this)->SetDword_0x10(src->bodyTintMask);
    Stub::SetDword_0x20(src->bodyTint);
    Stub::SetDword_0x1C(src->skinTint);
    ((Stub*)this)->SetDword_0x28(src->tattooTint);
    Stub::SetByte_0x18(src->tattoo);
    Stub::SetDword_0x2c((void*)src->hairColor);
    ((Stub*)this)->SetDword_0x30(src->eyesColor);
    SetMorphName(&src->headMorphName);
    decapitated = src->decapitated;
    SetHeight(src->height);
    SetRadius(src->radius);
    field0x128 = src->field0x128;
    tintBlock.operator=(&src->tintBlock);
    helmetFullFace = src->helmetFullFace;
    for (slot = 0; slot < 7; slot++) {
        SetSlotBaseItem(slot, src->slotBaseItem[slot]);
        SetSlotVariation(slot, src->slotVariation[slot]);
        SetSlotHeraldry(slot, src->slotHeraldry[slot]);
        SetSlotMaterialType(slot, src->slotMaterialType[slot]);
        SetSlotTintOverride(slot, src->slotTintOverride[slot]);
    }
    slot = 0;
    do {
        SetHeadPartVariation(slot, src->headPartVariation[slot]);
        ++slot;
    } while (slot < 6);
    morphRef.operator=(src->morphRef);
    loaded = true;
}

