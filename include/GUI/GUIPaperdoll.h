#pragma once
// GUI::GUIPaperdoll (sizeof 0x320): the character preview / head-morph
// paperdoll, derived from SmartData::SmartObject. Allocations: 0x007312DA,
// 0x00735517, 0x0073C2F8, 0x007BE449, 0x007C02ED all push 0x320. Constructor:
// 0x007BFE10; destructor: 0x007BCAA0 (deleting 0x007BD620).
#include "NoWinClassMacros.h"
#include "CAppearance.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "GUI/HeadPreset.h"
#include "Map.h"
#include "Math/Vector3f.h"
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
#include <utility>
#include <vector>
#include "CCCreature.h"

class GuiMovie;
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
namespace Gff4
{
class StructReader;
}
namespace Graphics
{
class IBaseObject;
class ISceneInstance;
class Texture;
} // namespace Graphics
namespace GraphicsStructures
{
class Morph;
class Object;
class SceneCamera;
} // namespace GraphicsStructures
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
    typedef std::pair<ECBase::ECString, unsigned int> TattooEntry;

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
        AttrUChar gender;              // +0x58 "Gender"
        AttrInt race;                  // +0x68 "Race"
        AttrInt characterClass;        // +0x78 "Class"
        AttrInt background;            // +0x88 "Background"
        AttrStr name;                  // +0x98 "Name"
        AttrUIntArr attributeIds;      // +0xC0 "AttributeIDs"
        AttrIntArr attributePoints;    // +0xDC "AttributePoints"
        AttrIntArr abilities;          // +0xF8 "Abilities"
        AttrFloatArr portraitSettings; // +0x114
        AttrStr filename;              // +0x130 "Filename"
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
        CommandCreateCreature(int req, CCCreature *src, GUIPaperdoll *pd, bool loadPreset,
                              bool noPoseSync); // 0x007B2070
        virtual ~CommandCreateCreature();       // slot 0, 0x007B2120
        virtual void Execute();                 // slot 1, 0x007C0BF0
        virtual void Finish();                  // slot 2, 0x007B1680
        int request;                            // +0x08
        int pad0C;                              // +0x0C
        CAppearance appearance;                 // +0x10
        CCCreature *pendingCreature;            // +0x200
        CCCreature *source;                     // +0x204
        GUIPaperdoll *paperdoll;                // +0x208
        bool loadPreset;                        // +0x20C
        bool noPoseSync;                        // +0x20D
    };

    DAO_DECLARE_CLASS_INFO(Messages::MessageReceiver::StaticClassInfo())

    GUIPaperdoll(int width, int height);         // 0x007BFE10
    GUIPaperdoll(const GUIPaperdoll &other);     // 0x007BDEE0
    virtual Messages::ClassInfo *GetClassInfo(); // override slot 0, 0x007BCD10
    virtual SmartData::SmartObject *Clone();     // override slot 1, 0x007BE420
    virtual void RegisterClass();                // override slot 2, 0x007BD8F0
    virtual void RegisterMessageHandlers();      // override slot 3, 0x007BD640
    virtual ~GUIPaperdoll();                     // override slot 4, 0x007BCAA0

    void RefreshTokens();                                             // 0x007B1720
    void UnregisterToken();                                           // 0x007B21B0
    void RemovePaperCreature();                                       // 0x007B2230
    void SetOrientation(const Quaternion *quaternion);                // 0x007B22A0
    void UpdateCharacterPortrait();                                   // 0x007B2AF0
    void SetModelParts3And4Flag(bool flag);                           // 0x007B2D80
    void LoadHeadFromCharFile(ECBase::ECString *fileName);            // 0x007B4210
    void Update(float dt);                                            // 0x007B4BB0
    void Refresh(CCCreature *hero, bool loadPreset, bool noPoseSync); // 0x007B8470
    void RefreshSourceCreature();                                     // 0x007B8870
    void Teardown();                                                  // 0x007B8D10
    // 0x007BB080 is an instance Shutdown() that tail-calls Teardown(); the
    // address library gives both 0x007BB080 and static 0x007BC7B0 the name
    // GUI::GUIPaperdoll::Shutdown, which C++ cannot overload in one class.
    void ShutdownInstance();
    void Setup();                                                                               // 0x007BB890
    void SetTextureHandle(Multithreading::SynchSafePointer<Graphics::Texture> handlePtr);       // 0x007BBF80
    void SetMode(int mode);                                                                     // 0x007BBFF0
    void SetCreature(CCCreature *source, bool loadHeadPreset, bool useCachedCreature, int arg); // 0x007BC110
    void BindToMovie(GuiMovie *movie);                                                          // 0x007BC600
    static void Shutdown();                                                                     // 0x007BC7B0
    void RegisterTokens();                                                                      // 0x007BD030
    void UpdateCharGenScreenshot();                                                             // 0x007C0190
    void WriteCharFile(const ECBase::ECString &path);                                           // 0x007BE490

    // Unmatched helper methods called by matched methods:
    void UpdateCamera(int preset);
    void RefreshPaperCreature(CAppearance *appearance);
    static void ReadCharFile(ECBase::ECString *fileName, CharData *out);
    void LoadHeadPresetFile(Gff4::StructReader *structReader, bool flag);
    void ReadSlidersFromRecipe();                     // 0x00805F20
    void ApplySliderValues(float *values, bool keep); // 0x00808510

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
    unsigned int GetNoseShapeCount();          // 0x007FE610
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
    unsigned int GetTattooCount();               // 0x007FF970
    float GetListIndex(const ECBase::ECString &name,
                       ECBase::ECDynArray<ECBase::ECString> list); // 0x007FFB70
    void SetMorphTexture(const ECBase::ECString &part, const ECBase::ECString &parameter,
                         const ECBase::ECString &texture); // 0x00802870
    void SetMorphMaterialFloat(const ECBase::ECString &part, const ECBase::ECString &parameter, int component,
                               float value); // 0x008029A0
    void SetMorphMaterialVector(const ECBase::ECString &part, const ECBase::ECString &parameter, int component,
                                const Math::VectorUA4f &value);  // 0x00802AB0
    void QueueMorphUpdate();                                     // 0x00802BF0
    void CommitHeadMorph();                                      // 0x00803000
    void SetMouthHeight(float value);                            // 0x00803300
    void SetLipSize(float value);                                // 0x00803330
    void SetMouthWidth(float value);                             // 0x00803360
    void SetOverbiteUnderbite(float value);                      // 0x00803390
    void SetEyeSpacing(float value);                             // 0x008033C0
    void SetEyeHeight(float value);                              // 0x008033F0
    void SetEyeSize(float value);                                // 0x00803420
    void SetEyeShadowIntensity(float value);                     // 0x00803450
    void SetEyeShape(float value);                               // 0x00803550
    void SetCheekboneDepth(float value);                         // 0x00803570
    void SetCheekboneWidth(float value);                         // 0x008035A0
    void SetCheekShallowFull(float value);                       // 0x008035D0
    void SetCheekboneHeight(float value);                        // 0x00803600
    void SetCheekWidth(float value);                             // 0x00803630
    void SetBrowDepth(float value);                              // 0x00803660
    void SetBrowHeight(float value);                             // 0x00803690
    void SetChinHeight(float value);                             // 0x008036C0
    void SetChinDepth(float value);                              // 0x008036F0
    void SetChinWidth(float value);                              // 0x00803720
    void SetJawWidth(float value);                               // 0x00803750
    void SetBridgeDepth(float value);                            // 0x00803780
    void SetBridgeWidth(float value);                            // 0x008037B0
    void SetNoseHeight(float value);                             // 0x008037E0
    void SetNoseDepth(float value);                              // 0x00803810
    void SetTipWidth(float value);                               // 0x00803840
    void SetNoseSize(float value);                               // 0x00803870
    void SetTipDepth(float value);                               // 0x008038A0
    void SetNostrilWidth(float value);                           // 0x008038D0
    void SetNoseShape(float value);                              // 0x00803900
    void SetEarHeight(float value);                              // 0x00803920
    void SetEarSize(float value);                                // 0x00803950
    void SetNeckThickness(float value);                          // 0x00803980
    void SetTattoo(float value);                                 // 0x008039B0
    void SetTattooIntensity(float value);                        // 0x00803C80
    void SetEyebrows(float value);                               // 0x00803DC0
    void SetStubble(float value);                                // 0x00803F60
    void SetBlushIntensity(float value);                         // 0x008040D0
    void SetLipIntensity(float value);                           // 0x008041D0
    void BuildTattooList(ECBase::ECDynArray<TattooEntry> *list); // 0x00804390
    void BuildSliderEntries(std::vector<SliderEntry> *sliders);  // 0x0080ADA0
    void SetEyeColor(float value);                               // 0x00804C60
    void SetEyeShadowColor(float value);                         // 0x00804D40
    void SetTattooColor(float value);                            // 0x00804F60
    void SetEyebrowColor(float value);                           // 0x008051E0
    void SetBeard(float value);                                  // 0x008055C0
    void SetHair(float value);                                   // 0x008052C0
    void SetHairColor(float value);                              // 0x008056A0
    void SetSkinComplexion(float value);                         // 0x00805800
    void SetSkinTone(float value);                               // 0x00805A00
    void SetBlushColor(float value);                             // 0x00805AE0
    void SetLipColor(float value);                               // 0x00805D00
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

    // The 50 head-morph slider values, copied as one block (rep movsd of 0x32 dwords in the copy constructor
    // 0x007BDEE0) and cleared as one (200 bytes in ResetMorphEditor 0x00808040).
    struct SliderValues
    {
        float mouthHeight;        // +0x00
        float lipSize;            // +0x04
        float mouthWidth;         // +0x08
        float overbiteUnderbite;  // +0x0C
        float eyeSpacing;         // +0x10
        float eyeHeight;          // +0x14
        float eyeSize;            // +0x18
        float eyeColor;           // +0x1C
        float eyeShadowColor;     // +0x20
        float eyeShadowIntensity; // +0x24
        float eyeShape;           // +0x28
        float cheekboneDepth;     // +0x2C
        float cheekboneWidth;     // +0x30
        float cheekShallowFull;   // +0x34
        float cheekboneHeight;    // +0x38
        float cheekWidth;         // +0x3C
        float browDepth;          // +0x40
        float browHeight;         // +0x44
        float chinHeight;         // +0x48
        float chinDepth;          // +0x4C
        float chinWidth;          // +0x50
        float jawWidth;           // +0x54
        float bridgeDepth;        // +0x58
        float bridgeWidth;        // +0x5C
        float noseHeight;         // +0x60
        float noseDepth;          // +0x64
        float tipWidth;           // +0x68
        float noseSize;           // +0x6C
        float tipDepth;           // +0x70
        float nostrilWidth;       // +0x74
        float noseShape;          // +0x78
        float earHeight;          // +0x7C
        float earSize;            // +0x80
        float neckThickness;      // +0x84
        float tattoo;             // +0x88
        float tattooColor;        // +0x8C
        float tattooIntensity;    // +0x90
        float eyebrows;           // +0x94
        float stubble;            // +0x98
        float eyebrowColor;       // +0x9C
        float headPreset;         // +0xA0
        float hair;               // +0xA4
        float beard;              // +0xA8
        float hairColor;          // +0xAC
        float skinComplexion;     // +0xB0
        float skinTone;           // +0xB4
        float blushColor;         // +0xB8
        float blushIntensity;     // +0xBC
        float lipColor;           // +0xC0
        float lipIntensity;       // +0xC4
    };

    CCCreature *sourceCreature; // +0x58
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        paperCreature;                                                      // +0x5C
    unsigned char ownsPaperCreature;                                        // +0x6C
    Graphics::IBaseObject *lightRig;                                        // +0x70
    Graphics::IBaseObject *lightProbe;                                      // +0x74
    Multithreading::SynchSafePointer<Graphics::Texture> renderTargetHandle; // +0x78
    Renderer::Renderer *renderer;                                           // +0x80
    Graphics::ISceneInstance *scene;                                        // +0x84
    GraphicsStructures::SceneCamera *sceneCamera;                           // +0x88
    SmartData::TokenStringNotifier tokenObserver;                           // +0x8C
    unsigned char morphUpdatesSuspended;                                    // +0xD8
    unsigned char updatesPortrait;                                          // +0xD9
    Map<unsigned int, unsigned int> tree;                                   // +0xDC
    ECBase::ECDynArray<int> abilityIds;                                     // +0xF0
    SmartData::Attribute<ECBase::ECDynArray<CharData *>, SmartData::IndexedPointerMemberLookup,
                         SmartData::InternalStorage, SmartData::ObserverNotification>
        seededCharacters;           // +0x100
    float rotationSpeed;            // +0x11C
    Quaternion creatureOrientation; // +0x120
    Vector3f creaturePosition;      // +0x130
    int paperdollMode;              // +0x140
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        cameraMode; // +0x144
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification>
        hasTattoo;                                                // +0x154
    float cameraPitch;                                            // +0x164
    Vector3f cameraPosition;                                      // +0x170
    Vector3f cameraTargetPosition;                                // +0x180
    Vector3f cameraPivot;                                         // +0x190
    Quaternion cameraOrientation;                                 // +0x1A0
    Quaternion cameraTargetOrientation;                           // +0x1B0
    int cameraBlendActive;                                        // +0x1C0
    int snapNextCameraPreset;                                     // +0x1C4
    float cameraBlendElapsed;                                     // +0x1C8
    float idleAnimationTimer;                                     // +0x1CC
    GraphicsStructures::Object *headMorphModel;                   // +0x1D0
    ECBase::ECDynArray<ECBase::ECString> headMorphPartNames;      // +0x1D4
    HeadPreset *morphRecipe;                                      // +0x1E4
    ECBase::ECDynArray<HeadPreset::ModelWeight> keptMorphWeights; // +0x1E8
    SliderValues sliderValues;                                    // +0x1F8
    ECBase::ECDynArray<TattooEntry> tattoos;                      // +0x2C0
    IPaperdollLister *lister2d0;                                  // +0x2D0
    int renderTargetWidth;                                        // +0x2D4
    int renderTargetHeight;                                       // +0x2D8
    ECBase::ECDynArray<Command *> commands;                       // +0x2DC
    CommandCreateMorph *lastMorph;                                // +0x2EC
    int creatureRequestId;                                        // +0x2F0
    int morphApplyRequestId;                                      // +0x2F4
    GraphicsStructures::Object *morphSub2f8;                      // +0x2F8
    ECBase::ECDynArray<ECBase::ECString> morphSub2fc;             // +0x2FC
    GUIPaperdoll *screenshotPaperdoll;                            // +0x30C
    Multithreading::SynchSafePointer<Graphics::Texture> sync310;  // +0x310
    int creatureSelectionMode;                                    // +0x318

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
    SliderEntry()
    {
    }
    SliderEntry(int morphId, unsigned int textId, Setter set, Getter get, bool integral, float lo, float hi)
        : id(morphId), text(textId), setter(set), getter(get), isInteger(integral), rangeMin(lo), rangeMax(hi)
    {
    }
    SliderEntry(int morphId, const wchar_t *text, Setter set, Getter get, bool integral, float lo, float hi)
        : id(morphId), text(text), setter(set), getter(get), isInteger(integral), rangeMin(lo), rangeMax(hi)
    {
    }
    union SetterSlot {
        __int64 align_;
        Setter fn;
        SetterSlot()
        {
        }
        SetterSlot(Setter f) : fn(f)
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

namespace GUI
{
bool __fastcall HasSavedPlayerMorph(GUIPaperdoll *);
} // namespace GUI
