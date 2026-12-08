#pragma once
// CAppearance: a creature's look (apr_base row, tints, slot models, head
// parts). 0x1F0 bytes: operator new(0x1F0) in CCCreature at 0x006B40D6,
// constructor 0x0074A440; the creature holds a pointer at +0x7B0.
#include "TintBlock.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "VC8StringOperations.h"
#include <vector>
#include <stddef.h>
namespace Gff4 { class BlockRef; }
namespace GraphicsStructures { class Morph; }

namespace ECBase
{
template <class T> class ECDynArray;
}

class CResGFF;
class CCItem;
class AnimBase;
class C2DASource;

class __declspec(align(16)) CAppearance
{
  public:
    CAppearance();                                     // 0x0074A440
    virtual ~CAppearance();                            // slot 0, 0x00749CB0 (body 0x00749C30)
    virtual int ReadFields(CResGFF *a, unsigned int *b, unsigned int flags); // slot 1, 0x00748E60
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct);      // slot 2
    virtual void SaveToStruct(Gff4::BlockRef *saveStruct);       // slot 3, 0x00748E90

    void ApplySkinTintToParts(TintBlock tint,
                              ECBase::ECDynArray<TintBlock> *parts); // 0x007494D0
    bool BodyModels(std::vector<ECBase::ECString> *names,
                    ECBase::ECDynArray<TintBlock> *tints); // 0x0074B7E0
    CAppearance(const CAppearance &src);                   // 0x007F41D0
    void ClearInventorySlot(int invSlot, CCItem *item);    // 0x007489C0
    void ClearSlots();                                     // 0x00748240
    void CopyFrom(CAppearance *src);                       // 0x0074A610
    void EquipmentPartName(ECBase::ECString *out,
                           unsigned char part); // 0x00748120 (a member: FindEquipmentPartNode passes ecx at 0x006A10F1)
    C2DASource *EquipmentVariationTable(unsigned int slot); // 0x00748550
    float ForScript_GetCreatureGoreLevel();                 // 0x00748520
    wchar_t GenderLetter(unsigned char param_1);            // 0x00749020 (callers pass this in ecx)
    ECBase::ECString GetBodyTintMaskFile();                 // 0x00748790
    Multithreading::SynchSafePointer<GraphicsStructures::Morph> *GetHeadMorph(bool loadNow);                     // 0x0074A7C0
    float GetHeadPartGore(unsigned char part);              // 0x00747ED0
    unsigned short GetHeadPartId(unsigned char part);       // 0x00747E70
    unsigned char GetHeadPartVariation(unsigned char part); // 0x00747E90
    unsigned int GetModelKind(unsigned char original);      // 0x007490D0
    unsigned short GetSlotBaseItem(unsigned char slot);     // 0x00747CF0
    float GetSlotGore(unsigned char slot);                  // 0x00747E30
    unsigned char GetSlotHeraldry(unsigned char slot);      // 0x00747D70
    int GetSlotMaterialType(unsigned char slot);            // 0x00747DB0
    int GetSlotSoundMatType(unsigned int slot);             // 0x007485D0
    int GetSlotTintOverride(unsigned char slot);            // 0x00747DF0
    unsigned char GetSlotVariation(unsigned char slot);     // 0x00747D30
    ECBase::ECString GetTattooMaskFile();                   // 0x007486C0
    bool HeadModels(ECBase::ECDynArray<ECBase::ECString> *names, bool flag,
                    bool fixed); // 0x0074B010
    // 0x00748160: a member that does not read this (ret 8, the arguments at
    // [esp+4] and [esp+8]); its callers load ecx with the appearance
    // (UpdateHeadPartVisibility 0x006A6C1F mov ecx,esi; SetupHeadParts
    // 0x006BFCD0)
    bool HeadPartName(ECBase::ECString *out, unsigned char part);
    C2DASource *HeadVariationTable(unsigned char part); // 0x00748630
    bool IsChestClothing() const;                       // 0x007480B0
    bool IsChestMassiveNoBoots() const;                 // 0x007480C0
    int IsDifferentFrom(CAppearance *other);            // 0x00747EF0
    bool LoadBodyTint(TintBlock *dest);                      // 0x00749B80
    bool LoadEyeTint(TintBlock *dest);                       // 0x00749BA0
    static bool __cdecl LoadFromCreatureTemplate(CAppearance *appearance,
                                                 ECBase::ECString *resref);                                 // 0x006A4F00
    bool LoadHairTint(TintBlock *dest);                                                              // 0x00749BC0
    bool LoadSkinTint(TintBlock *dest);                                                              // 0x00749B40
    bool LoadSlotTints(TintBlock *record, unsigned int slot);                                        // 0x00749BE0
    bool LoadTattooTint(TintBlock *dest);                                                            // 0x00749B60
    static int __cdecl ReadFromGff3(CAppearance *self, CResGFF *a, unsigned int *b, unsigned int flags); // 0x00748AE0
    ECBase::ECString PartModelName(unsigned int part, int head,
                                   bool useDefault); // 0x0074AB40
    void ResetHead();                                // 0x0074BA60
    void SetBodyTintMask(int value);                 // 0x00423EE0
    void SetBodyTint(int value);                     // 0x00747B70
    void SetSkinTint(int value);                     // 0x0081CDD0
    void SetTattooTint(int value);                   // 0x0054F750
    void SetEyesColor(unsigned int value);           // 0x00747B90
    void SetHairColor(unsigned int value);           // 0x005552B0
    void SetTattoo(unsigned char value);             // 0x00747B80
    void SetUnk54(unsigned int value);               // 0x00424090
    __forceinline unsigned short GetAppearanceType() const
    {
        return appearanceType;
    }
    // inline, not forced: CCCreature::BuildModel 0x006BDC70 spills its byte
    // result to the stack before pushing it (a plain member read does not)
    unsigned char GetGender() const
    {
        return gender;
    }
    unsigned short GetOriginalAppearanceType() const
    {
        return originalAppearanceType;
    }
    static bool __cdecl ApplyModelScale(const CAppearance *appearance,
                                        AnimBase *model); // 0x006A13C0
    static bool IsCombatHumanoid(unsigned int aprRow);    // 0x0069F030
    unsigned int GetRestrictionGroup();                   // 0x0071A210
    // The tint loaders (0x00749600..0x00749B10) never read `this`; they pass it on to the merge callback.
    typedef void(__thiscall *Merge)(void *, TintBlock *, TintBlock *);
    bool LoadTint(TintBlock *block, ECBase::ECString *name);                                       // 0x00749600, ret 8
    bool LoadTintFromGdaRow(TintBlock *block, int row, int tableId);                               // 0x007498F0, ret 0xC
    bool LoadTintFromGdaRowAndMerge(TintBlock *out, int row, int tableId, Merge merge);            // 0x007499B0
    bool LoadMaterialTypeTint(TintBlock *out, int row);                                            // 0x00749AE0
    bool LoadTintOverride(TintBlock *out, int row);                                                // 0x00749B10
    void SetGender(unsigned char g);  // 0x00747B50
    void SetGore(float value);        // 0x00747C40
    void SetHeadPartVariation(unsigned char part,
                              unsigned char value);  // 0x00747EB0
    void SetHeight(float h);                         // 0x007484E0
    void SetMorphName(const ECBase::ECString *name); // 0x00747BA0
    void SetOriginalType(unsigned short type);       // 0x00747B40
    void SetRadius(float r);                         // 0x007484A0
    void SetSlotBaseItem(unsigned char slot,
                         unsigned short baseItem);                  // 0x00747D10
    void SetSlotFromItem(unsigned int inv_slot, const CCItem *item_); // 0x00748DA0
    void SetSlotGore(unsigned char slot, float value);              // 0x00747E50
    void SetSlotHeraldry(unsigned char slot, unsigned char value);  // 0x00747D90
    void SetSlotMaterialType(unsigned char slot, int value);        // 0x00747DD0
    void SetSlotTintOverride(unsigned char slot, int value);        // 0x00747E10
    void SetSlotVariation(unsigned char slot,
                          unsigned char variation); // 0x00747D50
    static bool __cdecl SetupHeadParts(CAppearance *appearance,
                                       AnimBase *sink);                   // 0x006BFCD0
    void SizeFromAprBase(unsigned short type);                            // 0x00748A40
    static unsigned char SlotOfInventorySlot(unsigned int inventorySlot); // 0x007480D0
    static void __cdecl UpdateHeadPartVisibility(CAppearance *appearance,
                                                 AnimBase *model); // 0x006A6B90
    ECBase::ECString VariationModelName(C2DASource *table,
                                        unsigned char variation); // 0x00749200

    // +0x0 vftable
    unsigned int never_set_04[3];                    // +0x4: no function reads or writes these
    unsigned int bodyTintMask;                       // +0x10
    unsigned int originalBodyTintMask;               // +0x14
    unsigned char tattoo;                            // +0x18
    unsigned char tattooPad[3];                      // +0x19
    unsigned int skinTint;                           // +0x1C
    unsigned int bodyTint;                           // +0x20
    unsigned int originalBodyTint;                   // +0x24
    unsigned int tattooTint;                         // +0x28
    unsigned int hairColor;                          // +0x2C
    unsigned int eyesColor;                          // +0x30
    unsigned int never_set_34[3];                    // +0x34: not touched by the constructor or any
                                                     // matched function
    float f40;                                       // +0x40 (constructor stores 0.0)
    float f44;                                       // +0x44
    float f48;                                       // +0x48
    unsigned int never_set_4C;                       // +0x4C
    unsigned char gender;                            // +0x50
    unsigned char genderPad[3];                      // +0x51
    unsigned int dw54;                               // +0x54
    unsigned short appearanceType;                   // +0x58
    unsigned short originalAppearanceType;           // +0x5A
    bool loaded;                                     // +0x5C
    bool decapitated;                                // +0x5D
    bool helmetFullFace;                             // +0x5E
    unsigned char helmetPad;                         // +0x5F
    float radius;                                    // +0x60
    float height;                                    // +0x64
    float sizeExtent;                                // +0x68
    TintBlock tintBlock;                             // +0x6C
    unsigned char field0x128;                        // +0x128
    unsigned char field0x129;                        // +0x129
    unsigned short slotBaseItem[7];                  // +0x12A
    unsigned char slotVariation[7];                  // +0x138
    unsigned char slotHeraldry[7];                   // +0x13F
    unsigned char slotHeraldryPad[2];                // +0x146
    unsigned int slotMaterialType[7];                // +0x148
    unsigned int slotTintOverride[7];                // +0x164
    float gore[7];                                   // +0x180
    unsigned short headPartId[6];                    // +0x19C
    unsigned char headPartVariation[6];              // +0x1A8
    unsigned char headPartVariationPad[2];           // +0x1AE
    float headPartGore[6];                           // +0x1B0
    ECBase::ECString headMorphName;                  // +0x1C8
    Multithreading::SynchSafePointer<GraphicsStructures::Morph> morphRef; // +0x1E4
    unsigned int p3;                                 // +0x1EC
};

typedef char CAppearance_bodyTintMask_at_0x10[offsetof(CAppearance, bodyTintMask) == 0x10 ? 1 : -1];
typedef char CAppearance_gender_at_0x50[offsetof(CAppearance, gender) == 0x50 ? 1 : -1];
typedef char CAppearance_appearanceType_at_0x58[offsetof(CAppearance, appearanceType) == 0x58 ? 1 : -1];
typedef char CAppearance_radius_at_0x60[offsetof(CAppearance, radius) == 0x60 ? 1 : -1];
typedef char CAppearance_tintBlock_at_0x6C[offsetof(CAppearance, tintBlock) == 0x6C ? 1 : -1];
typedef char CAppearance_field0x128_at_0x128[offsetof(CAppearance, field0x128) == 0x128 ? 1 : -1];
typedef char CAppearance_slotBaseItem_at_0x12A[offsetof(CAppearance, slotBaseItem) == 0x12A ? 1 : -1];
typedef char CAppearance_slotHeraldry_at_0x13F[offsetof(CAppearance, slotHeraldry) == 0x13F ? 1 : -1];
typedef char CAppearance_gore_at_0x180[offsetof(CAppearance, gore) == 0x180 ? 1 : -1];
typedef char CAppearance_headMorphName_at_0x1C8[offsetof(CAppearance, headMorphName) == 0x1C8 ? 1 : -1];
typedef char CAppearance_morphRef_at_0x1E4[offsetof(CAppearance, morphRef) == 0x1E4 ? 1 : -1];
typedef char CAppearance_size_is_0x1F0[sizeof(CAppearance) == 0x1F0 ? 1 : -1];
