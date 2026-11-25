#pragma once
// GUI::GUIPaperdoll (sizeof 0x320: Clone 0x007BE420 allocates 0x320). A SmartObject; its primary vftable has 5 slots.
// Members from the matched functions (tools/classview.py) typed where the exe proves the type, padded where not.
// The floats at +0x1F8..+0x27C are the morph slider values, stored in the order SliderValueFromWeight indexes them;
// names that matched sources use for one slot sit together in an anonymous union.
#include "Messages/ClassInfo.h"
#include "Messages/MessageReceiver.h"
#include "SmartData/SmartObject.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/TokenStringNotifier.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Multithreading/SynchSafePointer.h"
#include <string>
#include <vector>
#include <stddef.h>
class Anim30c; class CCCreature; class CameraPresetMessage; class CharGenAssignAttributeMessage; class IPaperdollLister;
class PaperdollData; class VObj; class MorphModel;
namespace Graphics { class ISceneInstance; }
namespace Renderer { class Renderer; }

namespace GUI {
class GUIPaperdoll : public SmartData::SmartObject {
public:
    class Command; class CommandCreateMorph;
    typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrStr;
    typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrInt;
    typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUChar;
    // One tattoo of the list BuildTattooList fills (0x20 bytes: the name, then its component).
    class TattooEntry {
    public:
        std::wstring name;  // +0x0
        int component;  // +0x1C
    };
    // A saved character as the seeded-characters list holds it (0x158 bytes: Clone-like allocation at 0x007BB293).
    class CharData : public SmartData::SmartObject {
    public:
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrIntArr;
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrUIntArr;
        typedef SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloatArr;
        virtual ~CharData();  // slot 4, 0x007B7FC0
        CharData();  // 0x007B7A60
        CharData(const CharData& other);  // 0x007B7FE0
        AttrUChar a58;  // +0x58 "Gender"
        AttrInt a68;  // +0x68 "Race"
        AttrInt a78;  // +0x78 "Class"
        AttrInt a88;  // +0x88 "Background"
        AttrStr a98;  // +0x98 "Name"
        AttrUIntArr aC0;  // +0xC0 "AttributeIDs"
        AttrIntArr aDC;  // +0xDC "AttributePoints"
        AttrIntArr aF8;  // +0xF8 "Abilities"
        AttrFloatArr a114;  // +0x114
        AttrStr a130;  // +0x130 "Filename"
    };
    DAO_DECLARE_CLASS_INFO_MEMBER(&Messages::MessageReceiver::s_classInfo)
    virtual Messages::ClassInfo* GetClassInfo();  // override slot 0, 0x007BCD10
    virtual void* Clone();  // override slot 1, 0x007BE420
    virtual int RegisterClass();  // override slot 2, 0x007BD8F0
    virtual void RegisterMessageHandlers();  // override slot 3, 0x007BD640
    virtual ~GUIPaperdoll();  // override slot 4, 0x007BD620
    void BindToMovie(void* movie);  // 0x007BC600
    void BuildAndApplyHeadMorph(int unused);  // 0x00809D50
    void BuildMorphRecipe(void* recipe);  // 0x00809980
    void BuildTattooList(std::vector<TattooEntry>* list);  // 0x00804390
    void ClearPlayerCharMorph();  // 0x007FEED0
    void CommitHeadMorph();  // 0x00803000
    int FindMorphMaterialParam(ECBase::ECString* material, ECBase::ECString* parameter, int index);  // 0x007FF760
    int FindMorphMaterialVectorParam(ECBase::ECString* material, ECBase::ECString* parameter, int index);  // 0x007FF840
    int FindMorphTarget(void* name);  // 0x007FF570
    int FindMorphTexture(ECBase::ECString* part, ECBase::ECString* parameter);  // 0x007FF680
    GUIPaperdoll(int arg1, int arg2);  // 0x007BFE10
    float GetBeard();  // 0x007FDC10
    float GetBlushColor();  // 0x007FDC50
    float GetBlushIntensity();  // 0x007FDC60
    float GetBridgeDepth();  // 0x007FF1B0
    float GetBridgeWidth();  // 0x007FF1D0
    float GetBrowDepth();  // 0x007FF0F0
    float GetBrowHeight();  // 0x007FF110
    float GetCheekShallowFull();  // 0x007FF090
    float GetCheekWidth();  // 0x007FF0D0
    float GetCheekboneDepth();  // 0x007FF050
    float GetCheekboneHeight();  // 0x007FF0B0
    float GetCheekboneWidth();  // 0x007FF070
    float GetChinDepth();  // 0x007FF150
    float GetChinHeight();  // 0x007FF130
    float GetChinWidth();  // 0x007FF170
    float GetEarHeight();  // 0x007FF2B0
    float GetEarSize();  // 0x007FF2D0
    float GetEyeColor();  // 0x007FDB40
    float GetEyeHeight();  // 0x007FF010
    float GetEyeShadowColor();  // 0x007FDB50
    float GetEyeShadowIntensity();  // 0x007FDB60
    float GetEyeShape();  // 0x007FDB70
    void GetEyeShapeTargets(int shape, ECBase::ECString* outFace, ECBase::ECString* outLashes, float* outWeight);  // 0x007FE330
    float GetEyeSize();  // 0x007FF030
    float GetEyeSpacing();  // 0x007FEFF0
    float GetEyebrowColor();  // 0x007FDBE0
    float GetEyebrows();  // 0x007FDBC0
    float GetHair();  // 0x007FDC00
    float GetHairColor();  // 0x007FDC20
    float GetHeadPreset();  // 0x007FDBF0
    int GetHeroRaceGenderIndex();  // 0x007FDCF0
    float GetJawWidth();  // 0x007FF190
    float GetLipColor();  // 0x007FDC70
    float GetLipIntensity();  // 0x007FDC80
    float GetLipSize();  // 0x007FEF90
    float GetListIndex(void* name, std::vector<std::wstring> list);  // 0x007FFB70
    void GetMorphSliderScales(int id, float* lo, float* hi);  // 0x007FDD00
    float GetMorphTargetWeight(void* name);  // 0x007FF610
    float GetMouthHeight();  // 0x007FEF70
    float GetMouthWidth();  // 0x007FEFB0
    float GetNeckThickness();  // 0x007FF2F0
    float GetNoseDepth();  // 0x007FF210
    float GetNoseHeight();  // 0x007FF1F0
    float GetNoseShape();  // 0x007FDB80
    int GetNoseShapeCount();  // 0x007FE610
    void GetNoseShapeTarget(int shape, ECBase::ECString* outName, float* outWeight);  // 0x007FE650
    float GetNoseSize();  // 0x007FF250
    float GetNostrilWidth();  // 0x007FF290
    float GetOverbiteUnderbite();  // 0x007FEFD0
    float GetPortraitBackground();  // 0x007FE9A0
    float GetPortraitCameraDistance();  // 0x007FE940
    float GetPortraitExpression();  // 0x007FE9C0
    float GetPortraitExpressionMax();  // 0x007FDC90
    float GetPortraitLookUpDown();  // 0x007FE900
    float GetPortraitMoveLeftRight();  // 0x007FE960
    float GetPortraitMoveUpDown();  // 0x007FE980
    float GetPortraitTurnLeftRight();  // 0x007FE920
    static int GetRaceGenderIndex(CCCreature* creature);  // 0x007FDCA0
    float GetSkinComplexion();  // 0x007FDC30
    float GetSkinTone();  // 0x007FDC40
    float GetStubble();  // 0x007FDBD0
    float GetTattoo();  // 0x007FDB90
    float GetTattooColor();  // 0x007FDBA0
    int GetTattooCount();  // 0x007FF970
    float GetTattooIntensity();  // 0x007FDBB0
    float GetTipDepth();  // 0x007FF270
    float GetTipWidth();  // 0x007FF230
    bool HandleMessage_CharGenAssignAbilityMessage(void* param_1);  // 0x007B8900
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage* msg);  // 0x007B70C0
    bool HandleMessage_EquipmentChangedMessage(void* msg);  // 0x007B8880
    bool HandleMessage_RotatePaperdollCameraMessage(void* msg);  // 0x007B2430
    bool HandleMessage_RotatePaperdollLeftMessage(void* msg);  // 0x007B2310
    bool HandleMessage_RotatePaperdollRightMessage(void* msg);  // 0x007B23A0
    bool HandleMessage_SetCameraPresetMessage(CameraPresetMessage* msg);  // 0x007B49B0
    bool HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void* msg);  // 0x007BB3A0
    bool HandleMessage_UpdatePortraitMessage(void* msg);  // 0x007BC6C0
    void KeepNonSliderTargets();  // 0x0080AB30
    void LoadHeadFromCharFile(void* fileName);  // 0x007B4210
    void LoadHeadPreset(float preset, bool refresh, bool queue);  // 0x0080AC50
    void LoadHeadPresetByName(void* key);  // 0x0080AB80
    void QueueMorphUpdate();  // 0x00802BF0
    void Refresh(void* hero, bool loadPreset, bool noPoseSync);  // 0x007B8470
    void RefreshSourceCreature();  // 0x007B8870
    void RefreshTokens();  // 0x007B1720
    void RegisterHandler_CharGenAssignAbilityMessage();  // 0x007BAFF0
    void RegisterHandler_CharGenAssignAttributeMessage();  // 0x007B79D0
    void RegisterHandler_EquipmentChangedMessage();  // 0x007BAF70
    void RegisterHandler_LoadSeededCharactersMessage();  // 0x007BBE00
    void RegisterHandler_RotatePaperdollCameraMessage();  // 0x007B3410
    void RegisterHandler_RotatePaperdollLeftMessage();  // 0x007B3310
    void RegisterHandler_RotatePaperdollRightMessage();  // 0x007B3390
    void RegisterHandler_SetCameraPresetMessage();  // 0x007B4AF0
    void RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();  // 0x007BBE80
    void RegisterHandler_UpdatePortraitMessage();  // 0x007BC8E0
    void RegisterTokens();  // 0x007BD030
    void RemovePaperCreature();  // 0x007B2230
    void ResetMorphEditor();  // 0x00808040
    void SavePortraitSettingsToPlayerChar();  // 0x007FECF0
    void SetBeard(float value);  // 0x008055C0
    void SetBlushColor(float value);  // 0x00805AE0
    void SetBlushIntensity(float value);  // 0x008040D0
    void SetBridgeDepth(float value);  // 0x00803780
    void SetBridgeWidth(float value);  // 0x008037B0
    void SetBrowDepth(float value);  // 0x00803660
    void SetBrowHeight(float value);  // 0x00803690
    void SetCheekShallowFull(float value);  // 0x008035D0
    void SetCheekWidth(float value);  // 0x00803630
    void SetCheekboneDepth(float value);  // 0x00803570
    void SetCheekboneHeight(float value);  // 0x00803600
    void SetCheekboneWidth(float value);  // 0x008035A0
    void SetChinDepth(float value);  // 0x008036F0
    void SetChinHeight(float value);  // 0x008036C0
    void SetChinWidth(float value);  // 0x00803720
    void SetCreature(CCCreature* const source, bool loadHeadPreset, bool useCachedCreature, int arg);  // 0x007BC110
    void SetEarHeight(float value);  // 0x00803920
    void SetEarSize(float value);  // 0x00803950
    void SetEyeColor(float value);  // 0x00804C60
    void SetEyeHeight(float value);  // 0x008033F0
    void SetEyeShadowColor(float value);  // 0x00804D40
    void SetEyeShadowIntensity(float value);  // 0x00803450
    void SetEyeShape(float value);  // 0x00803550
    void SetEyeSize(float value);  // 0x00803420
    void SetEyeSpacing(float value);  // 0x008033C0
    void SetEyebrowColor(float value);  // 0x008051E0
    void SetEyebrows(float value);  // 0x00803DC0
    void SetHairColor(float value);  // 0x008056A0
    void SetHeadPreset(float value);  // 0x0080AD80
    void SetJawWidth(float value);  // 0x00803750
    void SetLipColor(float value);  // 0x00805D00
    void SetLipIntensity(float value);  // 0x008041D0
    void SetLipSize(float value);  // 0x00803330
    void SetMode(int mode);  // 0x007BBFF0
    void SetModelParts3And4Flag(bool flag);  // 0x007B2D80
    void SetMorphMaterialFloat(void* part, void* parameter, int component, float value);  // 0x008029A0
    void SetMorphMaterialVector(std::wstring* part, std::wstring* parameter, int component, const void* vector4);  // 0x00802AB0
    void SetMorphTargetWeight(const ECBase::ECString& name, float weight, bool add);  // 0x00807D10
    void SetMorphTexture(const std::wstring& part, const std::wstring& parameter, const std::wstring& texture);  // 0x00802870
    void SetMouthHeight(float value);  // 0x00803300
    void SetMouthWidth(float value);  // 0x00803360
    void SetNeckThickness(float value);  // 0x00803980
    void SetNoseDepth(float value);  // 0x00803810
    void SetNoseHeight(float value);  // 0x008037E0
    void SetNoseShape(float value);  // 0x00803900
    void SetNoseSize(float value);  // 0x00803870
    void SetNostrilWidth(float value);  // 0x008038D0
    void SetOrientation(float* quaternion);  // 0x007B22A0
    void SetOverbiteUnderbite(float value);  // 0x00803390
    void SetPortraitBackground(float value);  // 0x007FF450
    void SetPortraitCameraDistance(float value);  // 0x007FF390
    void SetPortraitExpression(float value);  // 0x007FF4E0
    void SetPortraitLookUpDown(float value);  // 0x007FF310
    void SetPortraitMoveLeftRight(float value);  // 0x007FF3D0
    void SetPortraitMoveUpDown(float value);  // 0x007FF410
    void SetPortraitTurnLeftRight(float value);  // 0x007FF350
    void SetSkinComplexion(float value);  // 0x00805800
    void SetSkinTone(float value);  // 0x00805A00
    void SetSliderTargetWeight(void* name, float value, bool positive_side, int mesh, bool keep);  // 0x00807F10
    void SetStubble(float value);  // 0x00803F60
    void SetTattoo(float value);  // 0x008039B0
    void SetTattooColor(float value);  // 0x00804F60
    void SetTattooIntensity(float value);  // 0x00803C80
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr);  // 0x007BBF80
    void SetTipDepth(float value);  // 0x008038A0
    void SetTipWidth(float value);  // 0x00803840
    void Setup();  // 0x007BB890
    static void Shutdown();  // 0x007BC7B0
    float SliderValueFromWeight(int id, float weight, bool invert, bool isSigned);  // 0x007FE9E0
    void SliderWeightFromValue(int id, float* value, bool invert, bool isSigned);  // 0x007FEBB0
    void Teardown();  // 0x007B8D10
    void UnregisterToken();  // 0x007B21B0
    void Update(float dt);  // 0x007B4BB0
    void UpdateCharGenScreenshot();  // 0x007C0190
    void UpdateCharacterPortrait();  // 0x007B2AF0

    void* field58;  // +0x58
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;  // +0x5C
    unsigned char flag6C;  // +0x6C
    char pad_006D[0x3];
    VObj* obj70;  // +0x70
    VObj* obj74;  // +0x74
    Multithreading::SynchSafePointer<void> field78;  // +0x78
    Renderer::Renderer* p80;  // +0x80
    Graphics::ISceneInstance* p84;  // +0x84
    void* unk88;  // +0x88
    SmartData::TokenStringNotifier tokenObserver;  // +0x8C
    unsigned char flagD8;  // +0xD8
    unsigned char flagD9;  // +0xD9
    char pad_00DA[0x2];
    char tree[0x14];  // +0xDC
    std::vector<unsigned int> field_0xF0;  // +0xF0
    SmartData::Attribute<ECBase::ECDynArray<CharData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr100;  // +0x100
    float field_0x11C;  // +0x11C
    char field_0x120[0x10];  // +0x120 a Quaternion
    char field_0x130[0x10];  // +0x130 a Vector3 (16 bytes aligned)
    int field140;  // +0x140
    AttrInt attr144;  // +0x144
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr154;  // +0x154
    char pad_0164[0x5C];  // +0x164 .. +0x1C0 head camera/portrait values (f164..f1B0)
    int field_0x1C0;  // +0x1C0
    int unk1C4;  // +0x1C4
    float field_0x1C8;  // +0x1C8
    float field1CC;  // +0x1CC
    MorphModel* field1D0;  // +0x1D0
    std::vector<std::wstring> vec1D4;  // +0x1D4
    PaperdollData* field_0x1E4;  // +0x1E4
    char vec1E8[0x10];  // +0x1E8 std::vector<HeadPreset::ModelWeight>
    union {  // +0x1F8
        float unk1F8;
        float mouthHeight;
    };
    union {  // +0x1FC
        float unk1FC;
        float lipSize;
    };
    union {  // +0x200
        float mouthWeight;
        float mouthWidth;
    };
    union {  // +0x204
        float unk204;
        float field_0x204;
    };
    union {  // +0x208
        float unk208;
        float eyeSpacing;
    };
    union {  // +0x20C
        float unk20C;
        float eyeHeight;
    };
    union {  // +0x210
        float eyeWeight;
        float eyeSize;
    };
    float field_0x214;  // +0x214
    char pad_0218[0x8];
    float unk220;  // +0x220
    union {  // +0x224
        float cheekboneWeight;
        float unk224;
    };
    union {  // +0x228
        float unk228;
        float cheekboneWidth;
    };
    union {  // +0x22C
        float unk22C;
        float field_0x22C;
    };
    union {  // +0x230
        float unk230;
        float cheekboneHeight;
    };
    float unk234;  // +0x234
    union {  // +0x238
        float browWeight;
        float unk238;
    };
    union {  // +0x23C
        float unk23C;
        float browHeight;
    };
    union {  // +0x240
        float unk240;
        float chinHeight;
    };
    union {  // +0x244
        float unk244;
        float chinDepth;
    };
    union {  // +0x248
        float unk248;
        float chinWidth;
    };
    union {  // +0x24C
        float unk24C;
        float jawWidth;
    };
    union {  // +0x250
        float bridgeWeight;
        float bridgeDepth;
    };
    union {  // +0x254
        float unk254;
        float bridgeWidth;
    };
    float unk258;  // +0x258
    union {  // +0x25C
        float unk25C;
        float noseDepth;
    };
    union {  // +0x260
        float field260;
        float tipWidth;
    };
    union {  // +0x264
        float unk264;
        float noseSize;
    };
    union {  // +0x268
        float tipWeight;
        float tipDepth;
    };
    float unk26C;  // +0x26C
    float noseShape;  // +0x270
    union {  // +0x274
        float unk274;
        float earHeight;
    };
    float unk278;  // +0x278
    float unk27C;  // +0x27C
    char pad_0280[0xC];
    float field_0x28C;  // +0x28C
    char pad_0290[0x1C];
    float field_0x2AC;  // +0x2AC
    char pad_02B0[0x10];
    ECBase::ECDynArray<TattooEntry> tattoos;  // +0x2C0
    IPaperdollLister* lister2d0;  // +0x2D0
    int field_0x2D4;  // +0x2D4
    int field_0x2D8;  // +0x2D8
    std::vector<Command*> commands2dc;  // +0x2DC
    CommandCreateMorph* lastMorph;  // +0x2EC
    int field2F0;  // +0x2F0
    int field2F4;  // +0x2F4
    char pad_02F8[0x4];  // +0x2F8
    std::vector<std::wstring> vec2FC;  // +0x2FC
    Anim30c* p30c;  // +0x30C
    Multithreading::SynchSafePointer<int> field310;  // +0x310
    int unk318;  // +0x318
    char pad_031C[0x4];  // +0x31C
};
}
typedef char GUI__GUIPaperdoll_size[sizeof(GUI::GUIPaperdoll) == 0x320 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field58[offsetof(GUI::GUIPaperdoll, field58) == 0x58 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attrCC[offsetof(GUI::GUIPaperdoll, attrCC) == 0x5C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_flag6C[offsetof(GUI::GUIPaperdoll, flag6C) == 0x6C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_obj70[offsetof(GUI::GUIPaperdoll, obj70) == 0x70 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field78[offsetof(GUI::GUIPaperdoll, field78) == 0x78 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_p80[offsetof(GUI::GUIPaperdoll, p80) == 0x80 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_tokenObserver[offsetof(GUI::GUIPaperdoll, tokenObserver) == 0x8C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_flagD8[offsetof(GUI::GUIPaperdoll, flagD8) == 0xD8 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field_0xF0[offsetof(GUI::GUIPaperdoll, field_0xF0) == 0xF0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attr100[offsetof(GUI::GUIPaperdoll, attr100) == 0x100 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field_0x11C[offsetof(GUI::GUIPaperdoll, field_0x11C) == 0x11C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field140[offsetof(GUI::GUIPaperdoll, field140) == 0x140 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attr144[offsetof(GUI::GUIPaperdoll, attr144) == 0x144 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attr154[offsetof(GUI::GUIPaperdoll, attr154) == 0x154 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field_0x1C0[offsetof(GUI::GUIPaperdoll, field_0x1C0) == 0x1C0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field1D0[offsetof(GUI::GUIPaperdoll, field1D0) == 0x1D0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_vec1D4[offsetof(GUI::GUIPaperdoll, vec1D4) == 0x1D4 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field_0x1E4[offsetof(GUI::GUIPaperdoll, field_0x1E4) == 0x1E4 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_vec1E8[offsetof(GUI::GUIPaperdoll, vec1E8) == 0x1E8 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_tattoos[offsetof(GUI::GUIPaperdoll, tattoos) == 0x2C0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_lister2d0[offsetof(GUI::GUIPaperdoll, lister2d0) == 0x2D0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_commands2dc[offsetof(GUI::GUIPaperdoll, commands2dc) == 0x2DC ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_vec2FC[offsetof(GUI::GUIPaperdoll, vec2FC) == 0x2FC ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_p30c[offsetof(GUI::GUIPaperdoll, p30c) == 0x30C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_field310[offsetof(GUI::GUIPaperdoll, field310) == 0x310 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_unk318[offsetof(GUI::GUIPaperdoll, unk318) == 0x318 ? 1 : -1];
typedef char GUI__GUIPaperdoll_TattooEntry_size[sizeof(GUI::GUIPaperdoll::TattooEntry) == 0x20 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CharData_size[sizeof(GUI::GUIPaperdoll::CharData) == 0x158 ? 1 : -1];
