#pragma once
#include "NoWinClassMacros.h"
// CClientExoApp: the client application object (g_clientExoApp, 0x00C327EC).
// The one definition of the class. From the exe: one base,
// SmartData::SmartObject at +0 (its tables are overridden in slots 0-4:
// GetClassInfo 0x005D94E0, Clone 0x005DC190, RegisterClass 0x005DC3A0,
// RegisterMessageHandlers 0x005DC380, destructor 0x005DB4A0); sizeof 0x2F0
// (data/structs.csv: operator new 0x2F0 in CreateInstance 0x005DCC20,
// constructor 0x005DC510). Every member below is stored or read by the
// constructor (0x005DC510) or by the function named at it; the types come from
// what the constructor builds (Initialize 0x005DB7F0 and LoadModuleResources
// 0x005D5080 build the pointees).
#include "SmartData/SmartObject.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/ExplicitObjectIDMemberLookup.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "CKeyboardLCD.h"
#include "Math/SineFade.h"
#include "Math/Vector3.h"
#include "ModuleInfo.h"
#include "NoWinClassMacros.h"
class GameModeLoadingState;
class CCAreaOfEffectObject;
class MapLocation;
class GameModeData;
#ifdef CreateFile
#undef CreateFile
#endif
#ifdef CreateMetaFile
#undef CreateMetaFile
#endif
#ifdef GetClassInfo
#undef GetClassInfo // windows.h macros, which would rename the overrides below
                    // (to GetClassInfoA, RegisterClassA)
#endif
#ifdef RegisterClass
#undef RegisterClass
#endif

class CClientOptions;
class CCObject;
class CCParty;
class CCCreature;
class CameraRig;
class MapObject;
class CCWayPoint;
class CItem;
class CCItem;
class ItemPossessor;
class CCArea;
class CCModule;
class CProjectile;
class CProjectileManager;
class CCPlayer;
class GameModeController;
class IGUISystem;
class AIMaster;
class ModuleResourceManager;
class ModuleInfo;
class ClientAIMaster;
class CNetLayer;
class CGameObjectArray;
class SaveLoadProxy;
class SaveGame;
class ScreenFade;
class GroupHostility;
class GraphicsDriver;
class CGameObject;
class CCTrigger;
class CCPlaceable;
class CCSoundObject;
class Journal;
class World;
class WorldMap;
class NameRegistry;
class CClientVirtualMachineCommands;
class CVirtualMachineCommands;
namespace GUI
{
class DragonAgeGUISystem;
}
namespace EC
{
class WorldTimer;
}
namespace Pathfinding
{
class World;
}

class GUIDialogResultMessage;
class LoadModuleSkipUnauthorizedMessage;
class CClientExoApp : public SmartData::SmartObject
{
  public:
    CClientExoApp();                       // 0x005DC510
    CClientExoApp(const CClientExoApp &o); // 0x005DAF60
    virtual Messages::ClassInfo *GetClassInfo();
    virtual SmartData::SmartObject *Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp(); // 0x005D9340 (the vftable slot 4 entry is the
                              // deleting destructor 0x005DB4A0)

    DAO_DECLARE_CLASS_INFO_OUT_OF_LINE() // StaticClassInfo 0x005D4A50
    static void *CreateInstance();       // 0x005DCC20
    static void DestroyInstance();       // 0x005D42C0
    // 0x00C327F4: the token root Initialize registers as "Objects" (0x10 bytes)
    static SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> s_objectsRoot;
    void SendLoadExternalSave(ECBase::ECString *path); // 0x005D6060

    bool Initialize();                                                            // 0x005DB7F0
    bool InitGraphicsDriver();                                                    // 0x004137C0 (folded ReturnTrue)
    bool InitializeGUISounds();                                                   // 0x005D44F0
    void ShutdownGame();                                                          // 0x005D7180
    bool FrameUpdate();                                                           // 0x005D7560
    void UpdateGUI(float delta, float time);                                      // 0x005D5460
    void UpdateSound(float dt);                                                   // 0x005D54B0
    void UpdateSoundListener();                                                   // 0x005D6610
    bool SetGUISystem(IGUISystem *sys);                                           // 0x005D4F20
    void DestroyGUISystem();                                                      // 0x005D4500
    int DeliverFrame(int sender, void *data, unsigned int size, int unconnected); // 0x005D4540 (returns 1)
    IGUISystem *GetGUISystem()
    {
        return guiSystem;
    } // inline in the exe's callers
    GameModeController *GetGameModeController()
    {
        return gameModeController;
    } // inline in the exe's callers

    CCModule *GetModule();                              // 0x005D4FC0: looks up +0x2B8 (moduleId)
    CameraRig *GetCamera();                             // 0x005D5000: [[+0x114]+0x74]+0x58
    Math::Vector4f GetCameraPosition();                 // 0x005D5020: its one caller, FrameUpdate, hands the
                                                        // result to a movaps (PhysicsManager slot 18)
    CCParty *GetParty();                                // 0x005D57C0: the player's (+0xD0) +0x58
    Journal *GetJournal();                              // 0x005D5810
    WorldMap *GetWorldMap();                            // 0x005D57E0
    CGameObject *GetGameObjectById(unsigned int id);    // 0x005D5840
    CCItem *GetItemById(unsigned int id);               // 0x005D5870 (the item object by id)
    CCCreature *GetCreatureById(unsigned int id);       // 0x005D58C0
    CCModule *GetModuleById(unsigned int id);           // 0x005D5910
    CCArea *GetAreaById(unsigned int id);               // 0x005D5960
    CCSoundObject *GetSoundObjectById(unsigned int id); // 0x005D59B0
    MapObject *GetMapObjectById(unsigned int id);       // 0x005D5A00
    MapLocation *GetMapLocationById(unsigned int id);   // 0x005D5A50
    CCTrigger *GetTriggerById(unsigned int id);         // 0x005D5AA0
    CProjectile *GetProjectileById(unsigned int id);    // 0x005D5AF0
    CCPlaceable *GetPlaceableById(unsigned int id);     // 0x005D5B40
    CCAreaOfEffectObject *GetAreaOfEffectObjectById(unsigned int id); // 0x005D5B90
    CCObject *GetObjectById(unsigned int id);                         // 0x005D5BE0
    ItemPossessor *GetItemPossessorById(unsigned int id);             // 0x005D5C20
    CCWayPoint *GetWayPointById(unsigned int id);                     // 0x005D5C60
    int GetControlledCreatureId();                                    // 0x005D5CA0: the player's (+0xD0) +0x5C, or
                                                                      // -1
    CCCreature *GetControlledCreature();                              // 0x005D5CC0: the controlled creature
                                                                      // (+0xD0 player, +0x5C id), or 0
    unsigned int GetControlledCreatureAreaId();                       // 0x005D5CD0
    CCArea *GetControlledCreatureArea();                              // 0x005D6B30
    int GetGameMode(); // 0x005D5E70: the game mode controller's (+0x114) mode, or
                       // -1
    void SetGameMode(int mode, int force, GameModeData *data); // 0x005D5E90
    GameModeLoadingState *GetLoadingData();                    // 0x005D5EA0

    ECBase::ECString BuildModulePath(const ECBase::ECString &name, unsigned char forWrite); // 0x005D4550
    int LoadModuleResources(const ECBase::ECString &moduleName); // 0x005D5080 (the argument is unused)
    int UnloadModuleResources();                                 // 0x005D5290
    void UnloadModule();                                         // 0x005D6A50
    ECBase::ECString BuildModuleFolder(const ECBase::ECString &alias,
                                       int module); // 0x005D5CF0
    ECBase::ECString BuildPackageFolder(const ECBase::ECString &package,
                                        const ECBase::ECString &alias); // 0x005D5DD0
    bool IsObjectInDialogOrCutscene(unsigned int objectId);             // 0x005D5600
    void SendShutdownTelemetry();                                       // 0x005D5640
    void SetWorldClocksStopped(bool paused);                            // 0x005D5540
    void SetPaused(bool paused, bool param2);                           // 0x005D6740
    void SetTimeScale(float target, float duration,
                      unsigned int id);                                                             // 0x005D81C0
    void ReleaseTimeScale(unsigned int id);                                                         // 0x005D8240
    void ResetTimeScale();                                                                          // 0x005D8E50
    void AcquireTimeScale(unsigned int creatureId);                                                 // 0x00745DF0
    void RemakeTreeBounds();                                                                        // 0x005D6C20
    void RaiseModulePresave();                                                                      // 0x005D6C40
    void RefreshAreaCreatureLightSubsets(CCArea *area);                                             // 0x005D6D10
    bool RunScriptOnControlledCreature(ECBase::ECString *scriptName);                               // 0x005D6B50
    void NewSaveGame();                                                                             // 0x005D4770
    void DeleteSaveGame();                                                                          // 0x005D4810
    void AutosaveAndWaitForLoading();                                                               // 0x005D5EC0
    bool BeginSave(int slot, int kind, const ECBase::ECString &path, const ECBase::ECString &name); // 0x005D7FC0
    bool LoadGameFromSlot(ECBase::ECString *path, unsigned int a2,
                          unsigned int a3);                                                 // 0x005DA500
    bool LoadGameFromFile(const ECBase::ECString &path);                                    // 0x005DA7B0
    int LoadModule(ECBase::ECString name, bool fromSave);                                   // 0x005D95C0
    void ReturnToStartMenu(int showCredits);                                                // 0x005DD310
    void PlayStartupMoviesOrReturnToStartMenu();                                            // 0x005DD5A0
    void SendResumeGame();                                                                  // 0x005D5FD0
    ModuleInfo *LoadModuleInfoFromCif(const ECBase::ECString &path, ECBase::ECString name); // 0x005D7840
    void RefreshModuleInfoList(ECBase::ECDynArray<ModuleInfo *> *modules);                  // 0x005DCD00

    // fields: data/structs.csv (CClientExoApp), each with the instruction that
    // reaches it
    SmartData::Attribute<ECBase::ECDynArray<ModuleInfo *>,
                         SmartData::IndexedPointerMemberLookup>
        moduleInfos;                               // +0x58: 0x005DC57A
    SmartData::Attribute<ECBase::ECString> attr74; // +0x74: 0x005DC59F
    int reserved9C;                                // +0x9C: zeroed 0x005DC5B8
    int reservedA0;                                // +0xA0: zeroed 0x005DC5BE
    ECBase::ECString str_a4;                       // +0xA4: constructed 0x005DC5C4
    ModuleResourceManager *moduleResourceManager;  // +0xC0: 0x005DBEA3 mov [esi+0xc0],eax in
                                                   // Initialize (a 0x94-byte object)
    ClientAIMaster *clientAIMaster;                // +0xC4: 0x005DB941 in Initialize (0x60-byte object)
    CNetLayer *netLayer;                           // +0xC8: 0x005DB890 CNetLayer::CreateInstance's answer
    CGameObjectArray *objectArray;                 // +0xCC: 0x005DB885 (a 1-byte object); 0x007E57E6 mov
                                                   // ecx,[ecx+0xcc] in CCAreaOfEffectObject's constructor
    CCPlayer *player;                              // +0xD0: 0x005DB989 mov [esi+0xd0],eax in Initialize
    EC::WorldTimer *worldTimer;                    // +0xD4: 0x005DB852 in Initialize (0x60-byte object)
    SmartData::Attribute<bool> pausedFlag;         // +0xD8: 0x005DC5FC
    SmartData::Attribute<bool> secondPausedFlag;   // +0xE8: 0x005DC610
    unsigned int pausedSince;                      // +0xF8: 0x005D6A0C in SetPaused
    unsigned int pausedTotal;                      // +0xFC: 0x005D6A28 in SetPaused
    bool worldClocksStopped;                       // +0x100: 0x005D5548 in SetWorldClocksStopped
    CProjectileManager *projectileManager;         // +0x104: 0x005D5125 mov [esi+0x104],eax in
                                                   // LoadModuleResources
    void *moduleSubsystem;                         // +0x108: zeroed 0x005DC638; released in UnloadModuleResources
    World *world;                                  // +0x10C: 0x005D73A3 mov edi,[esi+0x10c] in ShutdownGame
    GraphicsDriver *graphicsDriver;                // +0x110: zeroed 0x005DC644
    GameModeController *gameModeController;        // +0x114: 0x005D5E70 mov
                                                   // ecx,[ecx+0x114] in GetGameMode
    Pathfinding::World *pathfindingWorld;          // +0x118: 0x006B6079 mov ecx,[edx+0x118] in
                                                   // CCCreature::OnPositionChanged
    CKeyboardLCD keyboard;                         // +0x11C: 0x005DC656
    SaveGame *saveGame;                            // +0x14C: 0x005D4795 in NewSaveGame
    SaveLoadProxy *saveLoadProxy;                  // +0x150: 0x006BE295 mov ecx,[eax+0x150] in
                                                   // CCCreature::BuildModel
    ScreenFade *screenFade;                        // +0x154: 0x005DBFEB
    IGUISystem *guiSystem;                         // +0x158: 0x005D4F25 mov [ecx+0x158],esi in SetGUISystem
    int reserved15C;                               // +0x15C: set to 1 0x005DC675
    int reserved160;                               // +0x160: zeroed 0x005DC67F
    int reserved164;
    int reserved168;
    int reserved16C;
    Vector3 reservedVec170; // +0x170: 0x005DC685 fst x3 (a 16-byte slot: the fourth word
                            // is the next member)
    float reserved17C;      // +0x17C
    Vector3 reservedVec180; // +0x180: 0x005DC69D
    int reserved18C;        // +0x18C
    int reserved190;        // +0x190: zeroed 0x005DC6B5
    int reserved194;
    int reserved198;
    int reserved19C;
    int reserved1A0;
    int reserved1A4;
    int reserved1A8;
    AIMaster *aiMaster;             // +0x1AC: 0x0079AE27 mov ecx,[eax+0x1ac] in
                                    // CCTrigger::~CCTrigger
    GroupHostility *groupHostility; // +0x1B0: 0x005D515D in LoadModuleResources
    int reserved1B4;
    int reserved1B8;
    int reserved1BC;
    int reserved1C0;
    int reserved1C4;
    int reserved1C8;
    int reserved1CC;
    int reserved1D0;
    int reserved1D4;
    int reserved1D8;
    CClientVirtualMachineCommands *clientVirtualMachineCommands; // +0x1DC: 0x005DBB91
    NameRegistry *nameRegistry;                                  // +0x1E0: 0x005D741D in ShutdownGame
    CVirtualMachineCommands *scriptCommands;                     // +0x1E4: 0x005DBE22 in Initialize
    int netHostState;                                            // +0x1E8: 0x00A341A4 in CNetLayer::DisconnectFromHost
    ECBase::ECDynArray<ECBase::ECString> v1ec;                   // +0x1EC: 0x005DC721
    int reserved1FC;                                             // +0x1FC
    int reserved200;
    int playStartupMovies; // set to 1 0x005DC732
    int reserved208;
    int reserved20C;                                         // 0x005DC752 from [0xb5940c]
    int conversationParameter;                               // +0x210: 0x007EEDF1 in Conversation::RunAction
    unsigned char conversationAmbient;                       // +0x214: 0x007EEE00 in RunAction
    ECBase::ECString pendingLoadPath;                        // +0x218: 0x005DC764; LoadGameFromFile's path
    ECBase::ECString pendingLoadCharacter;                   // +0x234: 0x005DC774; LoadSelectedSlot's character
    unsigned int pendingLoadSlot;                            // +0x250
    unsigned int pendingLoadSlotKind;                        // +0x254
    ECBase::ECDynArray<ECBase::ECString> disabledAddInNames; // +0x258: 0x005DC785; AddInsManager::ClassifyAddInFiles
    ECBase::ECDynArray<ECBase::ECString> disabledAddInUids;  // +0x268: 0x005DC796
    ECBase::ECDynArray<ECBase::ECString> missingAddInNames;  // +0x278: 0x005DC7A7
    ECBase::ECDynArray<ECBase::ECString> unauthorizedAddInNames; // +0x288: 0x005DC7B8
    bool addInWarningAccepted;                                   // +0x298: cleared 0x005DC7C8
    bool field_0x299;                                            // +0x299: 0x005DAE19 in
                                                                 // HandleMessage_LoadModuleSkipUnauthorizedMessage
    ECBase::ECString moduleName;                                 // +0x29C: 0x005DC7D4
    unsigned int moduleId;                                       // +0x2B8: 0x005D4FD4 in GetModule
    Math::SineFade timeScale;                                    // +0x2BC: 0x005D77AA in FrameUpdate
    ECBase::ECDynArray<unsigned int> timeScaleHolds;             // +0x2DC: 0x005DC80F
    int reserved2EC;                                             // +0x2EC

    // Overloads the handler templates are named by
    // (Messages/Private/MemberFunctionMessageHandler.h); the registrations in the
    // sources use the library-named HandleMessage_<Message> members.
  public:
    bool HandleMessage(const ::GUIDialogResultMessage &message);
    bool HandleMessage(const ::LoadModuleSkipUnauthorizedMessage &message);
};

extern CClientExoApp *g_clientExoApp;
