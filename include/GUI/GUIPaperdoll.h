#pragma once
#include "NoWinClassMacros.h"
// GUI::GUIPaperdoll (sizeof 0x320): the character preview / head-morph
// paperdoll, derived from SmartData::SmartObject. Allocations: 0x007312DA,
// 0x00735517, 0x0073C2F8, 0x007BE449, 0x007C02ED all push 0x320. Constructor:
// 0x007BFE10; destructor: 0x007BCAA0 (deleting 0x007BD620).
#include "CAppearance.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "GUI/HeadPreset.h"
#include "Map.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "Multithreading/SynchSafePointer.h"
#include "Quaternion.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedMemberLookup.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NoMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/PointerMemberLookup.h"
#include "SmartData/SmartObject.h"
#include "SmartData/TokenStringNotifier.h"
#include <stddef.h>
#include <vector>
#include "CCCreature.h"

class CCCreature;
class CharGenAssignAbilityMessage;
class CharGenAssignAttributeMessage;
class EquipmentChangedMessage;
class LoadSeededCharactersMessage;
class RotatePaperdollCameraMessage;
class RotatePaperdollLeftMessage;
class RotatePaperdollRightMessage;
class SetCameraPresetMessage;
class UpdatePaperDollFromSeededCharacterMessage;
class UpdatePortraitMessage;

namespace ECResMan
{
class ReadRequest;
}
namespace Graphics
{
class IBaseObject;
class ISceneInstance;
} // namespace Graphics
namespace GraphicsStructures
{
class Morph;
class Object;
class SceneCamera;
} // namespace GraphicsStructures
namespace Messages
{
class ClassInfo;
}
namespace Renderer
{
class Renderer;
}

namespace GUI
{
class ComposeMorphTask;
class IPaperdollLister;

class GUIPaperdoll : public SmartData::SmartObject
{
  public:
    class SliderEntry;

    // One tattoo of the list BuildTattooList (0x00804390) fills: the name, then
    // its component (0x20 bytes).
    class TattooEntry
    {
      public:
        TattooEntry() : component(0)
        {
        }
        __forceinline TattooEntry(const ECBase::ECString &value, int part) : name(value), component(part)
        {
        }
        __forceinline TattooEntry(const wchar_t *value, int part) : name(value), component(part)
        {
        }
        ECBase::ECString name; // +0x0
        int component;         // +0x1C
    };

    // A saved character of the seeded-characters list (0x158 bytes: allocation at
    // 0x007BB293, CharData() 0x007B7A60).
    class CharData : public SmartData::SmartObject
    {
      public:
        typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            AttrStr;
        typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            AttrInt;
        typedef SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                     SmartData::ObserverNotification>
            AttrUChar;
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            AttrIntArr;
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            AttrUIntArr;
        typedef SmartData::Attribute<
            ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                                    SmartData::ObserverNotification> >,
            SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>
            AttrFloatArr;
        CharData();                      // 0x007B7A60
        CharData(const CharData &other); // 0x007B7FE0
        // No user-declared destructor: the original's is implicit (body 0x007B6FD0,
        // deleting 0x007B7FC0).
        AttrUChar a58;     // +0x58 "Gender"
        AttrInt a68;       // +0x68 "Race"
        AttrInt a78;       // +0x78 "Class"
        AttrInt a88;       // +0x88 "Background"
        AttrStr a98;       // +0x98 "Name"
        AttrUIntArr aC0;   // +0xC0 "AttributeIDs"
        AttrIntArr aDC;    // +0xDC "AttributePoints"
        AttrIntArr aF8;    // +0xF8 "Abilities"
        AttrFloatArr a114; // +0x114
        AttrStr a130;      // +0x130 "Filename"
    };

    // Queued asynchronous paperdoll command (0x08 bytes).
    class Command
    {
      public:
        Command() : busy(false)
        {
        }
        Command(int &outReq, int val)
        {
            outReq = val;
            busy = false;
        }
        virtual ~Command()
        {
        } // slot 0, 0x007B1650
        virtual void Execute() = 0; // slot 1
        virtual void Finish();      // slot 2
        bool busy;                  // +0x04
    };

    class CommandApplyMorph : public Command
    {
      public:
        CommandApplyMorph(GUIPaperdoll *pd) : Command(request, ++pd->morphApplyRequestId), paperdoll(pd)
        {
        }
        virtual void Execute();  // slot 1, 0x007C1390
        int request;             // +0x08
        GUIPaperdoll *paperdoll; // +0x0C
    };

    class CommandCreateMorph : public Command
    {
      public:
        CommandCreateMorph(int req, CCCreature *src, GUIPaperdoll *pd)
            : request(req), owner(0), worker(0), source(src), paperdoll(pd)
        {
        }
        virtual ~CommandCreateMorph(); // slot 0, 0x007B2A30
        virtual void Execute();        // slot 1, 0x007C11D0
        virtual void Finish();         // slot 2, 0x007B16F0
        int request;                   // +0x08
        ComposeMorphTask *owner;       // +0x0C
        ECResMan::ReadRequest *worker; // +0x10
        CCCreature *source;            // +0x14
        GUIPaperdoll *paperdoll;       // +0x18
    };

    class CommandCreateCreature : public Command
    {
      public:
        CommandCreateCreature(int req, void *src, void *pd, bool a,
                              bool b);    // 0x007B2070
        virtual ~CommandCreateCreature(); // slot 0, 0x007B2120
        virtual void Execute();           // slot 1, 0x007C0BF0
        virtual void Finish();            // slot 2, 0x007B1680
        int request;                      // +0x08
        int pad0C;                        // +0x0C
        CAppearance appearance;           // +0x10
        CCCreature *pendingCreature;      // +0x200
        CCCreature *source;               // +0x204
        GUIPaperdoll *paperdoll;          // +0x208
        bool flagA;                       // +0x20C
        bool flagB;                       // +0x20D
    };

    DAO_DECLARE_CLASS_INFO(Messages::MessageReceiver::StaticClassInfo())

    GUIPaperdoll(int arg1, int arg2);            // 0x007BFE10
    GUIPaperdoll(const GUIPaperdoll &other);     // 0x007BDEE0
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007BCD10
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007BE420
    virtual void RegisterClass();                // override slot 2, 0x007BD8F0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007BD640
    virtual ~GUIPaperdoll();                     // override slot 4, 0x007BCAA0

    void RefreshTokens();                                                                       // 0x007B1720
    void UnregisterToken();                                                                     // 0x007B21B0
    void RemovePaperCreature();                                                                 // 0x007B2230
    void SetOrientation(float *quaternion);                                                     // 0x007B22A0
    bool HandleMessage_RotatePaperdollLeftMessage(void *msg);                                   // 0x007B2310
    bool HandleMessage_RotatePaperdollRightMessage(void *msg);                                  // 0x007B23A0
    bool HandleMessage_RotatePaperdollCameraMessage(void *msg);                                 // 0x007B2430
    void UpdateCharacterPortrait();                                                             // 0x007B2AF0
    void SetModelParts3And4Flag(bool flag);                                                     // 0x007B2D80
    void RegisterHandler_RotatePaperdollLeftMessage();                                          // 0x007B3310
    void RegisterHandler_RotatePaperdollRightMessage();                                         // 0x007B3390
    void RegisterHandler_RotatePaperdollCameraMessage();                                        // 0x007B3410
    void LoadHeadFromCharFile(void *fileName);                                                  // 0x007B4210
    bool HandleMessage_SetCameraPresetMessage(const ::SetCameraPresetMessage *msg);             // 0x007B49B0
    void RegisterHandler_SetCameraPresetMessage();                                              // 0x007B4AF0
    void Update(float dt);                                                                      // 0x007B4BB0
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage *msg); // 0x007B70C0
    void RegisterHandler_CharGenAssignAttributeMessage();                                       // 0x007B79D0
    void Refresh(void *hero, bool loadPreset, bool noPoseSync);                                 // 0x007B8470
    void RefreshSourceCreature();                                                               // 0x007B8870
    bool HandleMessage_EquipmentChangedMessage(void *msg);                                      // 0x007B8880
    bool HandleMessage_CharGenAssignAbilityMessage(void *param_1);                              // 0x007B8900
    void Teardown();                                                                            // 0x007B8D10
    void RegisterHandler_EquipmentChangedMessage();                                             // 0x007BAF70
    void RegisterHandler_CharGenAssignAbilityMessage();                                         // 0x007BAFF0
    // 0x007BB080 is an instance Shutdown() that tail-calls Teardown(); the
    // address library gives both 0x007BB080 and static 0x007BC7B0 the name
    // GUI::GUIPaperdoll::Shutdown, which C++ cannot overload in one class.
    void ShutdownInstance();
    bool HandleMessage_LoadSeededCharactersMessage(void *msg);                                  // 0x007BB090
    bool HandleMessage_UpdatePaperDollFromSeededCharacterMessage(void *msg);                    // 0x007BB3A0
    void Setup();                                                                               // 0x007BB890
    void RegisterHandler_LoadSeededCharactersMessage();                                         // 0x007BBE00
    void RegisterHandler_UpdatePaperDollFromSeededCharacterMessage();                           // 0x007BBE80
    void SetTextureHandle(Multithreading::SynchSafePointer<int> handlePtr);                     // 0x007BBF80
    void SetMode(int mode);                                                                     // 0x007BBFF0
    void SetCreature(CCCreature *source, bool loadHeadPreset, bool useCachedCreature, int arg); // 0x007BC110
    void BindToMovie(void *movie);                                                              // 0x007BC600
    bool HandleMessage_UpdatePortraitMessage(void *msg);                                        // 0x007BC6C0
    static void Shutdown();                                                                     // 0x007BC7B0
    void RegisterHandler_UpdatePortraitMessage();                                               // 0x007BC8E0
    void RegisterTokens();                                                                      // 0x007BD030
    void UpdateCharGenScreenshot();                                                             // 0x007C0190
    void WriteCharFile(const ECBase::ECString &path);                                           // 0x007BE490

    // Unmatched helper methods called by matched methods:
    void UpdateCamera(int preset);
    void RefreshPaperCreature(CAppearance *appearance);
    static void ReadCharFile(void *fileName, CharData *out);
    void LoadHeadPresetFile(void *structReader, bool flag);
    void ReadSlidersFromRecipe();                    // 0x00805F20
    void ApplySliderValues(void *values, bool keep); // 0x00808510

    // Morph / portrait getters & setters (0x007FDB40 .. 0x0080AD80)
    float GetEyeColor();                                     // 0x007FDB40
    float GetEyeShadowColor();                               // 0x007FDB50
    float GetEyeShadowIntensity();                           // 0x007FDB60
    float GetEyeShape();                                     // 0x007FDB70
    float GetNoseShape();                                    // 0x007FDB80
    float GetTattoo();                                       // 0x007FDB90
    float GetTattooColor();                                  // 0x007FDBA0
    float GetTattooIntensity();                              // 0x007FDBB0
    float GetEyebrows();                                     // 0x007FDBC0
    float GetStubble();                                      // 0x007FDBD0
    float GetEyebrowColor();                                 // 0x007FDBE0
    float GetHeadPreset();                                   // 0x007FDBF0
    float GetHair();                                         // 0x007FDC00
    float GetBeard();                                        // 0x007FDC10
    float GetHairColor();                                    // 0x007FDC20
    float GetSkinComplexion();                               // 0x007FDC30
    float GetSkinTone();                                     // 0x007FDC40
    float GetBlushColor();                                   // 0x007FDC50
    float GetBlushIntensity();                               // 0x007FDC60
    float GetLipColor();                                     // 0x007FDC70
    float GetLipIntensity();                                 // 0x007FDC80
    float GetPortraitExpressionMax();                        // 0x007FDC90
    static int GetRaceGenderIndex(CCCreature *creature);     // 0x007FDCA0
    int GetHeroRaceGenderIndex();                            // 0x007FDCF0
    void GetMorphSliderScales(int id, float *lo, float *hi); // 0x007FDD00
    unsigned int GetEyeShapeCount();                         // 0x00A11120
    void GetEyeShapeTargets(int shape, ECBase::ECString *outFace, ECBase::ECString *outLashes,
                            float *outWeight); // 0x007FE330
    int GetNoseShapeCount();                   // 0x007FE610
    void GetNoseShapeTarget(int shape, ECBase::ECString *outName,
                            float *outWeight); // 0x007FE650
    float GetPortraitLookUpDown();             // 0x007FE900
    float GetPortraitTurnLeftRight();          // 0x007FE920
    float GetPortraitCameraDistance();         // 0x007FE940
    float GetPortraitMoveLeftRight();          // 0x007FE960
    float GetPortraitMoveUpDown();             // 0x007FE980
    float GetPortraitBackground();             // 0x007FE9A0
    float GetPortraitExpression();             // 0x007FE9C0
    float SliderValueFromWeight(int id, float weight, bool invert,
                                bool isSigned); // 0x007FE9E0
    void SliderWeightFromValue(int id, float *value, bool invert,
                               bool isSigned);                // 0x007FEBB0
    void SavePortraitSettingsToPlayerChar();                  // 0x007FECF0
    void ClearPlayerCharMorph();                              // 0x007FEED0
    float GetMouthHeight();                                   // 0x007FEF70
    float GetLipSize();                                       // 0x007FEF90
    float GetMouthWidth();                                    // 0x007FEFB0
    float GetOverbiteUnderbite();                             // 0x007FEFD0
    float GetEyeSpacing();                                    // 0x007FEFF0
    float GetEyeHeight();                                     // 0x007FF010
    float GetEyeSize();                                       // 0x007FF030
    float GetCheekboneDepth();                                // 0x007FF050
    float GetCheekboneWidth();                                // 0x007FF070
    float GetCheekShallowFull();                              // 0x007FF090
    float GetCheekboneHeight();                               // 0x007FF0B0
    float GetCheekWidth();                                    // 0x007FF0D0
    float GetBrowDepth();                                     // 0x007FF0F0
    float GetBrowHeight();                                    // 0x007FF110
    float GetChinHeight();                                    // 0x007FF130
    float GetChinDepth();                                     // 0x007FF150
    float GetChinWidth();                                     // 0x007FF170
    float GetJawWidth();                                      // 0x007FF190
    float GetBridgeDepth();                                   // 0x007FF1B0
    float GetBridgeWidth();                                   // 0x007FF1D0
    float GetNoseHeight();                                    // 0x007FF1F0
    float GetNoseDepth();                                     // 0x007FF210
    float GetTipWidth();                                      // 0x007FF230
    float GetNoseSize();                                      // 0x007FF250
    float GetTipDepth();                                      // 0x007FF270
    float GetNostrilWidth();                                  // 0x007FF290
    float GetEarHeight();                                     // 0x007FF2B0
    float GetEarSize();                                       // 0x007FF2D0
    float GetNeckThickness();                                 // 0x007FF2F0
    void SetPortraitLookUpDown(float value);                  // 0x007FF310
    void SetPortraitTurnLeftRight(float value);               // 0x007FF350
    void SetPortraitCameraDistance(float value);              // 0x007FF390
    void SetPortraitMoveLeftRight(float value);               // 0x007FF3D0
    void SetPortraitMoveUpDown(float value);                  // 0x007FF410
    void SetPortraitBackground(float value);                  // 0x007FF450
    void SetPortraitExpression(float value);                  // 0x007FF4E0
    int FindMorphTarget(const ECBase::ECString &name);        // 0x007FF570
    float GetMorphTargetWeight(const ECBase::ECString &name); // 0x007FF610
    int FindMorphTexture(const ECBase::ECString &part,
                         const ECBase::ECString &parameter); // 0x007FF680
    int FindMorphMaterialParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                               int index); // 0x007FF760
    int FindMorphMaterialVectorParam(const ECBase::ECString &material, const ECBase::ECString &parameter,
                                     int index); // 0x007FF840
    int GetTattooCount();                        // 0x007FF970
    float GetListIndex(const ECBase::ECString &name,
                       ECBase::ECDynArray<ECBase::ECString> list); // 0x007FFB70
    void SetMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter,
                         const ECBase::ECString &texture); // 0x00802870
    void SetMorphMaterialFloat(const ECBase::ECString &part, const ECBase::ECString &parameter, int component,
                               float value); // 0x008029A0
    void SetMorphMaterialVector(const ECBase::ECString &part, const ECBase::ECString &parameter, int component,
                                const Math::VectorUA4f &value); // 0x00802AB0
    void QueueMorphUpdate();                                    // 0x00802BF0
    void CommitHeadMorph();                                     // 0x00803000
    void SetMouthHeight(float value);                           // 0x00803300
    void SetLipSize(float value);                               // 0x00803330
    void SetMouthWidth(float value);                            // 0x00803360
    void SetOverbiteUnderbite(float value);                     // 0x00803390
    void SetEyeSpacing(float value);                            // 0x008033C0
    void SetEyeHeight(float value);                             // 0x008033F0
    void SetEyeSize(float value);                               // 0x00803420
    void SetEyeShadowIntensity(float value);                    // 0x00803450
    void SetEyeShape(float value);                              // 0x00803550
    void SetCheekboneDepth(float value);                        // 0x00803570
    void SetCheekboneWidth(float value);                        // 0x008035A0
    void SetCheekShallowFull(float value);                      // 0x008035D0
    void SetCheekboneHeight(float value);                       // 0x00803600
    void SetCheekWidth(float value);                            // 0x00803630
    void SetBrowDepth(float value);                             // 0x00803660
    void SetBrowHeight(float value);                            // 0x00803690
    void SetChinHeight(float value);                            // 0x008036C0
    void SetChinDepth(float value);                             // 0x008036F0
    void SetChinWidth(float value);                             // 0x00803720
    void SetJawWidth(float value);                              // 0x00803750
    void SetBridgeDepth(float value);                           // 0x00803780
    void SetBridgeWidth(float value);                           // 0x008037B0
    void SetNoseHeight(float value);                            // 0x008037E0
    void SetNoseDepth(float value);                             // 0x00803810
    void SetTipWidth(float value);                              // 0x00803840
    void SetNoseSize(float value);                              // 0x00803870
    void SetTipDepth(float value);                              // 0x008038A0
    void SetNostrilWidth(float value);                          // 0x008038D0
    void SetNoseShape(float value);                             // 0x00803900
    void SetEarHeight(float value);                             // 0x00803920
    void SetEarSize(float value);                               // 0x00803950
    void SetNeckThickness(float value);                         // 0x00803980
    void SetTattoo(float value);                                // 0x008039B0
    void SetTattooIntensity(float value);                       // 0x00803C80
    void SetEyebrows(float value);                              // 0x00803DC0
    void SetStubble(float value);                               // 0x00803F60
    void SetBlushIntensity(float value);                        // 0x008040D0
    void SetLipIntensity(float value);                          // 0x008041D0
    void BuildTattooList(std::vector<TattooEntry> *list);       // 0x00804390
    void BuildSliderEntries(std::vector<SliderEntry> *sliders); // 0x0080ADA0
    void SetEyeColor(float value);                              // 0x00804C60
    void SetEyeShadowColor(float value);                        // 0x00804D40
    void SetTattooColor(float value);                           // 0x00804F60
    void SetEyebrowColor(float value);                          // 0x008051E0
    void SetBeard(float value);                                 // 0x008055C0
    void SetHair(float value);                                  // 0x008052C0
    void SetHairColor(float value);                             // 0x008056A0
    void SetSkinComplexion(float value);                        // 0x00805800
    void SetSkinTone(float value);                              // 0x00805A00
    void SetBlushColor(float value);                            // 0x00805AE0
    void SetLipColor(float value);                              // 0x00805D00
    void SetMorphTargetWeight(const ECBase::ECString &name, float weight,
                              bool add); // 0x00807D10
    void SetSliderTargetWeight(const ECBase::ECString &name, float value, bool positive_side, int mesh,
                               bool keep);                       // 0x00807F10
    void ResetMorphEditor();                                     // 0x00808040
    void BuildMorphRecipe(HeadPreset *recipe);                   // 0x00809980
    void BuildAndApplyHeadMorph(int unused);                     // 0x00809D50
    void KeepNonSliderTargets();                                 // 0x0080AB30
    void LoadHeadPresetByName(const ECBase::ECString *key);      // 0x0080AB80
    void LoadHeadPreset(float preset, bool refresh, bool queue); // 0x0080AC50
    void SetHeadPreset(float value);                             // 0x0080AD80

    static Multithreading::SynchSafePointer<GraphicsStructures::Morph> s_pendingHeadMorph;
    static const float s_initialCameraPitch;
    static float s_cameraBlendExtraSeconds;
    static const float s_morphWeightThreshold;

    CCCreature *sourceCreature; // +0x58
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        paperCreature;    // +0x5C
    unsigned char flag6C; // +0x6C
    char pad_006D[0x3];
    Graphics::IBaseObject *obj70;                             // +0x70
    Graphics::IBaseObject *obj74;                             // +0x74
    Multithreading::SynchSafePointer<int> renderTargetHandle; // +0x78
    Renderer::Renderer *p80;                                  // +0x80
    Graphics::ISceneInstance *p84;                            // +0x84
    GraphicsStructures::SceneCamera *sceneCamera;             // +0x88
    SmartData::TokenStringNotifier tokenObserver;             // +0x8C
    unsigned char flagD8;                                     // +0xD8
    unsigned char flagD9;                                     // +0xD9
    char pad_00DA[0x2];
    Map<unsigned int, unsigned int> tree; // +0xDC
    ECBase::ECDynArray<int> vecF0;        // +0xF0
    SmartData::Attribute<ECBase::ECDynArray<CharData *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        attr100;                     // +0x100
    float rotationSpeed;             // +0x11C
    Quaternion creatureOrientation;  // +0x120
    Math::Vector4f creaturePosition; // +0x130
    int paperdollMode;               // +0x140
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr144; // +0x144
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        attr154;                                        // +0x154
    float cameraPitch;                                  // +0x164
    float field_0x168;                                  // +0x168
    float field_0x16C;                                  // +0x16C
    Math::Vector4f cameraPosition;                      // +0x170
    Math::Vector4f cameraTargetPosition;                // +0x180
    Math::Vector4f cameraPivot;                         // +0x190
    Quaternion cameraOrientation;                       // +0x1A0
    Quaternion cameraTargetOrientation;                 // +0x1B0
    int cameraBlendActive;                              // +0x1C0
    int snapNextCameraPreset;                           // +0x1C4
    float cameraBlendElapsed;                           // +0x1C8
    float idleAnimationTimer;                           // +0x1CC
    GraphicsStructures::Object *headMorphModel;         // +0x1D0
    ECBase::ECDynArray<ECBase::ECString> vec1D4;        // +0x1D4
    HeadPreset *morphRecipe;                            // +0x1E4
    ECBase::ECDynArray<HeadPreset::ModelWeight> vec1E8; // +0x1E8
    float mouthHeight;                                  // +0x1F8
    float lipSize;                                      // +0x1FC
    float mouthWidth;                                   // +0x200
    float overbiteUnderbite;                            // +0x204
    float eyeSpacing;                                   // +0x208
    float eyeHeight;                                    // +0x20C
    float eyeSize;                                      // +0x210
    float eyeColor;                                     // +0x214
    float eyeShadowColor;                               // +0x218
    float eyeShadowIntensity;                           // +0x21C
    float eyeShape;                                     // +0x220
    float cheekboneDepth;                               // +0x224
    float cheekboneWidth;                               // +0x228
    float cheekShallowFull;                             // +0x22C
    float cheekboneHeight;                              // +0x230
    float cheekWidth;                                   // +0x234
    float browDepth;                                    // +0x238
    float browHeight;                                   // +0x23C
    float chinHeight;                                   // +0x240
    float chinDepth;                                    // +0x244
    float chinWidth;                                    // +0x248
    float jawWidth;                                     // +0x24C
    float bridgeDepth;                                  // +0x250
    float bridgeWidth;                                  // +0x254
    float noseHeight;                                   // +0x258
    float noseDepth;                                    // +0x25C
    float tipWidth;                                     // +0x260
    float noseSize;                                     // +0x264
    float tipDepth;                                     // +0x268
    float nostrilWidth;                                 // +0x26C
    float noseShape;                                    // +0x270
    float earHeight;                                    // +0x274
    float earSize;                                      // +0x278
    float neckThickness;                                // +0x27C
    float tattoo;                                       // +0x280
    float tattooColor;                                  // +0x284
    float tattooIntensity;                              // +0x288
    float eyebrows;                                     // +0x28C
    float stubble;                                      // +0x290
    float eyebrowColor;                                 // +0x294
    float headPreset;                                   // +0x298
    float hair;                                         // +0x29C
    float beard;                                        // +0x2A0
    float hairColor;                                    // +0x2A4
    float skinComplexion;                               // +0x2A8
    float skinTone;                                     // +0x2AC
    float blushColor;                                   // +0x2B0
    float blushIntensity;                               // +0x2B4
    float lipColor;                                     // +0x2B8
    float lipIntensity;                                 // +0x2BC
    ECBase::ECDynArray<TattooEntry> tattoos;            // +0x2C0
    IPaperdollLister *lister2d0;                        // +0x2D0
    int renderTargetWidth;                              // +0x2D4
    int renderTargetHeight;                             // +0x2D8
    ECBase::ECDynArray<Command *> commands;             // +0x2DC
    CommandCreateMorph *lastMorph;                      // +0x2EC
    int creatureRequestId;                              // +0x2F0
    int morphApplyRequestId;                            // +0x2F4
    GraphicsStructures::Object *morphSub2f8;            // +0x2F8
    ECBase::ECDynArray<ECBase::ECString> morphSub2fc;   // +0x2FC
    GUIPaperdoll *screenshotPaperdoll;                  // +0x30C
    Multithreading::SynchSafePointer<int> sync310;      // +0x310
    int creatureSelectionMode;                          // +0x318

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h).
    bool HandleMessage(const ::CharGenAssignAbilityMessage &message);
    bool HandleMessage(const ::CharGenAssignAttributeMessage &message);
    bool HandleMessage(const ::EquipmentChangedMessage &message);
    bool HandleMessage(const ::LoadSeededCharactersMessage &message);
    bool HandleMessage(const ::RotatePaperdollCameraMessage &message);
    bool HandleMessage(const ::RotatePaperdollLeftMessage &message);
    bool HandleMessage(const ::RotatePaperdollRightMessage &message);
    bool HandleMessage(const ::SetCameraPresetMessage &message);
    bool HandleMessage(const ::UpdatePaperDollFromSeededCharacterMessage &message);
    bool HandleMessage(const ::UpdatePortraitMessage &message);
};
} // namespace GUI

// One row of the appearance slider list BuildSliderEntries (0x0080ADA0) fills
// (0x50 bytes, copied by the out-of-line std::vector<SliderEntry>::push_back
// 0x00800A80): the morph id, the slider's text, its setter and getter, whether
// it steps in whole numbers, and its range. +0x2C and +0x4C are never written.
class GUI::GUIPaperdoll::SliderEntry
{
  public:
    typedef void (GUIPaperdoll::*Setter)(float);
    typedef float (GUIPaperdoll::*Getter)();
    __forceinline SliderEntry()
    {
    }
    __forceinline SliderEntry(int morphId, unsigned int textId, Setter set, Getter get, bool integral, float lo,
                              float hi)
        : id(morphId), text(textId), setter(set), getter(get), isInteger(integral), rangeMin(lo), rangeMax(hi)
    {
    }
    __forceinline SliderEntry(int morphId, const wchar_t *text, Setter set, Getter get, bool integral, float lo,
                              float hi)
        : id(morphId), text(text), setter(set), getter(get), isInteger(integral), rangeMin(lo), rangeMax(hi)
    {
    }
    union SetterSlot {
        __int64 align_;
        Setter fn;
        __forceinline SetterSlot()
        {
        }
        __forceinline SetterSlot(Setter f) : fn(f)
        {
        }
    };
    int id;            // +0x00
    LocString text;    // +0x04
    SetterSlot setter; // +0x30 (8-byte aligned delegate)
    Getter getter;     // +0x38
    bool isInteger;    // +0x40
    float rangeMin;    // +0x44
    float rangeMax;    // +0x48
};

typedef char GUI__GUIPaperdoll_size[sizeof(GUI::GUIPaperdoll) == 0x320 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_sourceCreature[offsetof(GUI::GUIPaperdoll, sourceCreature) == 0x58 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_paperCreature[offsetof(GUI::GUIPaperdoll, paperCreature) == 0x5C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_tokenObserver[offsetof(GUI::GUIPaperdoll, tokenObserver) == 0x8C ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_tree[offsetof(GUI::GUIPaperdoll, tree) == 0xDC ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_vecF0[offsetof(GUI::GUIPaperdoll, vecF0) == 0xF0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attr100[offsetof(GUI::GUIPaperdoll, attr100) == 0x100 ? 1 : -1];
typedef char
    GUI__GUIPaperdoll_off_creatureOrientation[offsetof(GUI::GUIPaperdoll, creatureOrientation) == 0x120 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_attr144[offsetof(GUI::GUIPaperdoll, attr144) == 0x144 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_headMorphModel[offsetof(GUI::GUIPaperdoll, headMorphModel) == 0x1D0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_mouthHeight[offsetof(GUI::GUIPaperdoll, mouthHeight) == 0x1F8 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_tattoos[offsetof(GUI::GUIPaperdoll, tattoos) == 0x2C0 ? 1 : -1];
typedef char GUI__GUIPaperdoll_off_commands[offsetof(GUI::GUIPaperdoll, commands) == 0x2DC ? 1 : -1];
typedef char
    GUI__GUIPaperdoll_off_screenshotPaperdoll[offsetof(GUI::GUIPaperdoll, screenshotPaperdoll) == 0x30C ? 1 : -1];
typedef char
    GUI__GUIPaperdoll_off_creatureSelectionMode[offsetof(GUI::GUIPaperdoll, creatureSelectionMode) == 0x318 ? 1 : -1];
typedef char GUI__GUIPaperdoll_TattooEntry_size[sizeof(GUI::GUIPaperdoll::TattooEntry) == 0x20 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CharData_size[sizeof(GUI::GUIPaperdoll::CharData) == 0x158 ? 1 : -1];
typedef char GUI__GUIPaperdoll_Command_size[sizeof(GUI::GUIPaperdoll::Command) == 0x08 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CommandApplyMorph_size[sizeof(GUI::GUIPaperdoll::CommandApplyMorph) == 0x10 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CommandCreateMorph_size[sizeof(GUI::GUIPaperdoll::CommandCreateMorph) == 0x1C ? 1 : -1];
typedef char
    GUI__GUIPaperdoll_CommandCreateCreature_size[sizeof(GUI::GUIPaperdoll::CommandCreateCreature) == 0x210 ? 1 : -1];
typedef char GUI__GUIPaperdoll_CommandCreateCreature_off_appearance
    [offsetof(GUI::GUIPaperdoll::CommandCreateCreature, appearance) == 0x10 ? 1 : -1];
typedef char GUI__GUIPaperdoll_SliderEntry_size[sizeof(GUI::GUIPaperdoll::SliderEntry) == 0x50 ? 1 : -1];
