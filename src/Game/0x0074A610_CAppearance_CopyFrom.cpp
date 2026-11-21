struct TintBlock {
    char pad[0xBC];
    void* operator=(const void* source);
};

struct ResourceHandle {
    int pad;
    void operator=(const void* source);
};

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

class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;                 // +0x10
    char pad1[0x18 - 0x14];
    unsigned char tattoo;                      // +0x18
    char pad1b[0x1C - 0x19];
    unsigned int skinTint;                     // +0x1C
    unsigned int bodyTint;                     // +0x20
    char pad1c[0x28 - 0x24];
    unsigned int tattooTint;                   // +0x28
    unsigned int hairColor;                    // +0x2C
    unsigned int eyesColor;                    // +0x30
    char pad1d[0x50 - 0x34];
    unsigned char gender;                      // +0x50
    char pad2[0x54 - 0x51];
    unsigned int dw54;                         // +0x54
    unsigned short appearanceType;             // +0x58
    unsigned short originalAppearanceType;     // +0x5A
    bool loaded;                               // +0x5C
    bool decapitated;                          // +0x5D
    bool helmetFullFace;                       // +0x5E
    char pad4[0x60 - 0x5F];
    float radius;                              // +0x60
    float height;                              // +0x64
    char pad5[0x6C - 0x68];
    TintBlock tintBlock;                       // +0x6C
    unsigned char field0x128;                  // +0x128
    char pad6[0x12A - 0x129];
    unsigned short slotBaseItem[7];            // +0x12A
    unsigned char slotVariation[7];            // +0x138
    unsigned char slotHeraldry[7];             // +0x13F
    char pad7[0x148 - 0x146];
    unsigned int slotMaterialType[7];          // +0x148
    unsigned int slotTintOverride[7];          // +0x164
    char pad8[0x1A8 - 0x180];
    unsigned char headPartVariation[6];        // +0x1A8
    char pad9[0x1C8 - 0x1AE];
    int headMorphName[7];                      // +0x1C8
    ResourceHandle morphRef;                   // +0x1E4

    void SetOriginalType(unsigned short type);
    void SetGender(unsigned char g);
    void SizeFromAprBase(unsigned short type);
    void SetGore(float gore);
    void SetMorphName(const void* name);
    void SetHeight(float h);
    void SetRadius(float r);
    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    void SetSlotVariation(unsigned char slot, unsigned char variation);
    void SetSlotHeraldry(unsigned char slot, unsigned char value);
    void SetSlotMaterialType(unsigned char slot, int value);
    void SetSlotTintOverride(unsigned char slot, int value);
    void SetHeadPartVariation(unsigned char part, unsigned char value);

    float ForScript_GetCreatureGoreLevel();
    void CopyFrom(CAppearance* src);
};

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
    morphRef.operator=(&src->morphRef);
    loaded = true;
}

