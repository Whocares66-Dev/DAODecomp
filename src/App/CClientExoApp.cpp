#include "PCH/AppPCH.h"
#include "Math/MathEpsilon.h"
#include "CClientOptions.h"
#include "CameraRig.h"
#include "AbilityChains.h"
#include "Animation/AnimationManager.h"
#include "EC/WorldTimer.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"
#include "Eclipse/IGraphicsInternal.h"
#include "EclipseGame.h"
#include "OnlineFeatures.h"
#include "GUI/GUITactics.h"
#include "GUI/GUICredits.h"
#include "SaveGameMessage.h"
#include "LoadExternalSaveMessage.h"
#include "Messages/DataStream.h"
#include "Resources.h"
#include "LocString.h"
#include "CProjectileManager.h"
#include "CVirtualMachine.h"
#include "GameModeLoadingData.h"
#include "Clock.h"
#include "AddInsManager.h"
#include "ECResMan/ResMan.h"
#include "ECFileAccess/FileAccess.h"
#include "PopupData.h"
#include "GroupHostility.h"
#include "ModuleResourceManager.h"
#include "CTlkTable.h"
#include "CRules.h"
#include "CClientVirtualMachineCommands.h"
#include "CVirtualMachineCommands.h"
#include "CNetLayer.h"
#include "Pathfinding/World.h"
#include "NameRegistry.h"
#include "ClientAIMaster.h"
#include "SaveLoadProxy.h"
#include "ResumeGameMessage.h"
#include "ScreenFade.h"
#include "SmartData/TokenManager.h"
#include "SmartData/TokenStringObserver.h"
#include "GameModeLoadingState.h"
#include "GameModePregame.h"
#include "GameModePregameData.h"
#include "Physics/PhysicsManager.h"
#ifdef CreateFile
#undef CreateFile
#endif
#include "CClientExoApp.h"
#include "CCParty.h"
#include "CreatureAbilities.h"
#include "GUI/DragonAgeGUISystem.h"
#include "GameModeController.h"
#include "CCPlayer.h"
#include "CCModule.h"
#include "CGameObjectArray.h"
#ifdef CreateFile
#undef CreateFile
#endif
#include "SaveGame.h"
#include "ECFileAccess/DirectoryEntry.h"
#include "Gff4/ImageView.h"
#include "EclipsePrivate/CContentRenderer.h"
#include "MessageRegistry.h"
#include "Messages/MessageFactoryRegistry.h"
#include "GameModeCutscene.h"
#include "SoundManager.h"
#include "CreatureArea.h"
#include "GUI/DialogBoxClosedMessage.h"
#include "GUIDialogResultMessage.h"
#include "LoadModuleSkipUnauthorizedMessage.h"
#include "CCArea.h"
#include "CScriptEvent.h"
#include "EC/ChunkManager.h"
#include "FloatyLayer.h"
#include "GameModeDialog.h"
#include "GameModeLoading.h"
#include "GameModeMovie.h"
#include "TutorialControl.h"
#include "BuildVersion.h"
#include "World.h"
#include <time.h>
#include "GraphicsDriver.h"
#include "Gff4/FlatFile.h"
#include "Journal.h"

// External COMDATs owned by GroupHostility.cpp, AIMaster.cpp, OfferManager.cpp,
// and AddInsManager.cpp.
template <> ECBase::ECString *SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::GetValueAddress();
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::Attribute(const ECBase::ECString &);
template <> SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup>::~Attribute();
template <> void ECBase::ECDynArray<unsigned int>::RemoveValue(const unsigned int &);
template <> ECBase::ECDynArray<PrereqItem>::ECDynArray(const ECBase::ECDynArray<PrereqItem> &);
template <> ECBase::ECDynArray<SaveGame::AddInNames>::ECDynArray(unsigned int);

// File-scope constants in .rdata (0x00B00080..0x00B00093) immediately preceding SaveGameMessage's vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const unsigned __int64 kSaveGameBudgetHighUs = 200000ULL; // 0x00B00080
extern const unsigned __int64 kSaveGameBudgetLowUs = 50000ULL;   // 0x00B00088
extern const float kSaveGameMathPi = 3.1415927f;                 // 0x00B00090

Messages::ClassInfo SaveGameMessage::s_classInfo = {-1, 0};
Messages::ClassInfo ResumeGameMessage::s_classInfo = {-1, 0};
Messages::ClassInfo LoadExternalSaveMessage::s_classInfo = {-1, 0};
Messages::ClassInfo GUIDialogResultMessage::s_classInfo = {-1, 0};
Messages::ClassInfo LoadModuleSkipUnauthorizedMessage::s_classInfo = {-1, 0};
Messages::ClassInfo CClientExoApp::s_classInfo = {-1, 0};

unsigned int SaveGameMessage::GetType::s_guard;
unsigned int ResumeGameMessage::GetType::s_guard;
unsigned int LoadExternalSaveMessage::GetType::s_guard;
unsigned int GUIDialogResultMessage::GetType::s_guard;
unsigned int LoadModuleSkipUnauthorizedMessage::GetType::s_guard;

static __forceinline void LinkGameMessageParent()
{
    if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

#ifdef CreateFile
#undef CreateFile
#endif

namespace Animation
{
void InitializeLookAtThresholds(); // 0x006C9E80

} // namespace Animation
unsigned int g_randomSeed = 0; // 0x00C327E8: the srand seed Initialize keeps

extern CClientOptions *g_ClientOptions;

class CCParty;

class WorldMap;

template __declspec(noinline) bool std::vector<unsigned int>::empty() const;

class CCModule;

extern CClientExoApp *g_clientExoApp;

// the exe calls the import thunk 0x0041E870 directly (no dllimport)
extern "C" unsigned long __stdcall GetTickCount();

static __forceinline void PlayPauseDucking(const ECBase::ECString &path)
{
    SoundManager::Get()->PlayOneShot(&const_cast<ECBase::ECString &>(path), 0, false, 0);
}

static __forceinline void StopPauseDucking(const ECBase::ECString &path)
{
    SoundManager::Get()->StopByPath(&const_cast<ECBase::ECString &>(path));
}

inline Messages::Private::MessageHandler::MessageHandler()
{
}

typedef Messages::Private::MemberFunctionMessageHandler< ::CClientExoApp, LoadModuleSkipUnauthorizedMessage,
                                                         &::CClientExoApp::HandleMessage>
    SkipUnauthorizedHandler;

inline SkipUnauthorizedHandler *ConstructSkipUnauthorizedHandler(
    void *storage, bool (CClientExoApp::*fn)(const LoadModuleSkipUnauthorizedMessage &))
{
    SkipUnauthorizedHandler *h = new (storage) SkipUnauthorizedHandler();
    h->SetHandlerFn(fn);
    return h;
}

extern const unsigned char DAT_00B593FA;

extern const unsigned char DAT_00B593FB;

extern const unsigned char DAT_00B593FC;

extern const unsigned char DAT_00B593FD;

extern const unsigned char DAT_00B593FE;

extern const unsigned char DAT_00B593FF;

extern const unsigned char DAT_00B59400;

extern const unsigned char DAT_00B59401;

extern const unsigned char DAT_00B59404;

extern const unsigned char DAT_00B59406;

extern const unsigned char DAT_00B59408;

extern const bool DAT_00B59409;

extern const int DAT_00B5940C;

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

extern int g_udpNetworkHandle;

extern ECBase::ECString g_emptyString;

extern Eclipse::IGraphicsInternal *g_graphics;

extern CTlkTable *g_tlkTable;

extern CRules *g_rules;

__forceinline ECBase::ECString &StrF0(EclipseGame *g)
{
    return g->strF0;
}

__forceinline void RemoveTokenRoot(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->RemoveRoot(tm->tokens.GetMemberId((void *)&name));
}

__forceinline void ClearTokenObject(const ECBase::ECString &name)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->tokens.GetMemberId((void *)&name));
}

__forceinline void UnloadTlkFile(const ECBase::ECString &name)
{
    g_tlkTable->UnloadFile(name);
}

__forceinline void ReplaceAllStr(ECBase::ECString &target, const ECBase::ECString &from, const ECBase::ECString &to)
{
    target.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

__forceinline void ReleaseRimStr(const ECBase::ECString &name)
{
    ECResMan::Manager()->ReleaseRim(name);
}

// From src/App/0x005DC3A0_CClientExoApp_RegisterClass.cpp

struct ListenerFrame
{
    Math::Float4 orient;
    Math::Vector4f vel;
    Math::Vector4f pos;
};

typedef Messages::Private::MemberFunctionMessageHandler< ::CClientExoApp, GUIDialogResultMessage,
                                                         &::CClientExoApp::HandleMessage>
    DialogHandler;

inline DialogHandler *ConstructHandler(void *storage, bool (CClientExoApp::*fn)(const GUIDialogResultMessage &))
{
    DialogHandler *h = new (storage) DialogHandler();
    h->SetHandlerFn(fn);
    return h;
}

// From src/App/0x005D42C0_CClientExoApp_DestroyInstance.cpp

static __forceinline void ReplaceModuleText(ECBase::ECString &name, const ECBase::ECString &from,
                                            const ECBase::ECString &to)
{
    name.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline void LoadModuleRim(const ECBase::ECString &name, int fallback)
{
    ECResMan::Manager()->LoadRim(const_cast<ECBase::ECString *>(&name), false, 0, 0, fallback, fallback, fallback);
}

// From src/Messaging/0x005D4110_SaveGameMessage_SaveGameMessage.cpp
// FUNCTION: 0x005D4110
SaveGameMessage::SaveGameMessage() : Messages::GameMessage(), slot(0), kind(0), name()
{
}

// From src/Messaging/0x005D4170_SaveGameMessage_GetType.cpp
// FUNCTION: 0x005D4170
void *SaveGameMessage::GetType()
{
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D41B0_SaveGameMessage_InitType.cpp
// FUNCTION: 0x005D41B0
void SaveGameMessage::InitType()
{
    if ((SaveGameMessage::GetType::s_guard & 1) == 0)
    {
        SaveGameMessage::GetType::s_guard = SaveGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x005D4210_SaveGameMessage_Read.cpp
// FUNCTION: 0x005D4210
void SaveGameMessage::Read(void *stream)
{
    Messages::DataStream *ar = (Messages::DataStream *)stream;
    ar->ReadInt32(&this->slot);
    ar->ReadInt32(&this->kind);
    ar->ReadString(&this->name);
}

// From src/Messaging/0x005D4250_SaveGameMessage_SaveGameMessage_constSaveGameMessage.cpp
// FUNCTION: 0x005D4250
SaveGameMessage::SaveGameMessage(const SaveGameMessage &other)
    : Messages::GameMessage(other), slot(other.slot), kind(other.kind), name(other.name)
{
}

// FUNCTION: 0x005D42C0
void CClientExoApp::DestroyInstance()
{
    if (g_clientExoApp != 0)
    {
        delete g_clientExoApp;
        g_clientExoApp = 0;
    }
}

// From src/Messaging/0x005D42E0_ResumeGameMessage_GetType.cpp
// FUNCTION: 0x005D42E0
void *ResumeGameMessage::GetType()
{
    if ((ResumeGameMessage::GetType::s_guard & 1) == 0)
    {
        ResumeGameMessage::GetType::s_guard = ResumeGameMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4320_ResumeGameMessage_InitType.cpp
// FUNCTION: 0x005D4320
void ResumeGameMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((s_classInfo.id == -1) && ((Messages::GameMessage::GetType::s_guard & 1) == 0))
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x005D4380_LoadExternalSaveMessage_LoadExternalSaveMessage.cpp
// FUNCTION: 0x005D4380
LoadExternalSaveMessage::LoadExternalSaveMessage() : Messages::GameMessage()
{
}

// From src/Messaging/0x005D43E0_LoadExternalSaveMessage_GetType.cpp
// FUNCTION: 0x005D43E0
void *LoadExternalSaveMessage::GetType()
{
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard = LoadExternalSaveMessage::GetType::s_guard | 1;
        LinkGameMessageParent();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4420_LoadExternalSaveMessage_InitType.cpp
// FUNCTION: 0x005D4420
void LoadExternalSaveMessage::InitType()
{
    if ((LoadExternalSaveMessage::GetType::s_guard & 1) == 0)
    {
        LoadExternalSaveMessage::GetType::s_guard = LoadExternalSaveMessage::GetType::s_guard | 1;
        LinkGameMessageParent();
        s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (s_classInfo.id == -1 && (Messages::GameMessage::GetType::s_guard & 1) == 0)
    {
        Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
        Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// From src/Messaging/0x005D4480_LoadExternalSaveMessage_LoadExternalSaveMessage_constLoadExternalSaveMessage.cpp
// FUNCTION: 0x005D4480
LoadExternalSaveMessage::LoadExternalSaveMessage(const LoadExternalSaveMessage &other)
    : Messages::GameMessage(other), name(other.name)
{
}

// FUNCTION: 0x005D44F0
bool CClientExoApp::InitializeGUISounds()
{
    return guiSystem->vf18();
}

// FUNCTION: 0x005D4500
void CClientExoApp::DestroyGUISystem()
{
    if (guiSystem != 0)
    {
        guiSystem->Shutdown();
        if (guiSystem != 0)
        {
            delete guiSystem;
        }
        guiSystem = 0;
    }
}

// FUNCTION: 0x005D4540
int CClientExoApp::DeliverFrame(int, void *, unsigned int, int)
{
    return 1;
}

// FUNCTION: 0x005D4550
ECBase::ECString CClientExoApp::BuildModulePath(const ECBase::ECString &name, unsigned char forWrite)
{
    ECBase::ECString result;
    AddInsManager *mgr = EclipseGame::Get()->GetAddInManager();
    if (mgr->IsModuleAddInEnabled(name) == true)
    {
        bool a, b, flag;
        mgr->FindAddInFolder(name, &a, &b, &flag);
        if (flag)
            result = (L"BUILD_ADDINS:" + name) + L"\\" + L"Module";
        else
            result = (L"ADDINS:" + name) + L"\\" + L"Module";
    }
    else
    {
        if (forWrite)
            result = (L"WRITE_MODULES:" + name);
        else
            result = (L"MODULES:" + name);
    }
    return result;
}

// FUNCTION: 0x005D4740
ECBase::ECString __stdcall Resources::BuildPackagePath(const ECBase::ECString &name)
{
    return L"PACKAGES:" + name;
}

// FUNCTION: 0x005D4770
void CClientExoApp::NewSaveGame()
{
    SaveGame *old = saveGame;
    if (old != 0)
    {
        old->SaveGame::~SaveGame();
        ::operator delete(old);
        saveGame = 0;
    }
    SaveGame *sg = new SaveGame();
    saveGame = sg;
    sg->CreateFile();
}

// FUNCTION: 0x005D4810
void CClientExoApp::DeleteSaveGame()
{
    SaveGame *sg = saveGame;
    if (sg != 0)
    {
        sg->SaveGame::~SaveGame();
        ::operator delete(sg);
        saveGame = 0;
    }
}

// FUNCTION: 0x005D4840
int CVirtualMachineCmdImplementer::GetWaitUntilDelay()
{
    return 500;
}

// FUNCTION: 0x005D4850
int CVirtualMachineCmdImplementer::GetWaitUntilTimeout()
{
    return 30000;
}

// FUNCTION: 0x005D4880
GUIDialogResultMessage::GUIDialogResultMessage() : result(0)
{
}

// FUNCTION: 0x005D48E0
void *GUIDialogResultMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// FUNCTION: 0x005D4910
void GUIDialogResultMessage::InitType()
{
    if ((GUIDialogResultMessage::GetType::s_guard & 1) == 0)
    {
        GUIDialogResultMessage::GetType::s_guard = GUIDialogResultMessage::GetType::s_guard | 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x005D4930
GUIDialogResultMessage::GUIDialogResultMessage(const GUIDialogResultMessage &other)
    : Messages::Message(other), result(other.result), text(other.text)
{
}

// From src/Messaging/0x005D4A00_LoadModuleSkipUnauthorizedMessage_GetType.cpp
// FUNCTION: 0x005D4A00
void *LoadModuleSkipUnauthorizedMessage::GetType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

// From src/Messaging/0x005D4A30_LoadModuleSkipUnauthorizedMessage_InitType.cpp
// FUNCTION: 0x005D4A30
void LoadModuleSkipUnauthorizedMessage::InitType()
{
    if ((GetType::s_guard & 1) == 0)
    {
        GetType::s_guard = GetType::s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
}

// FUNCTION: 0x005D4A50
inline __declspec(noinline) Messages::ClassInfo *CClientExoApp::StaticClassInfo()
{
    DAO_CLASS_INFO_BODY(SmartData::SmartObject::StaticClassInfo())
}

// FUNCTION: 0x005D4AB0 GameModeData::~GameModeData

// FUNCTION: 0x005D4AC0
void *GUIDialogResultMessage::Create()
{
    return new GUIDialogResultMessage();
}

// FUNCTION: 0x005D4B30
void *LoadModuleSkipUnauthorizedMessage::Create()
{
    return new LoadModuleSkipUnauthorizedMessage();
}

// From src/Messaging/0x005D4CF0_SaveGameMessage_Clone.cpp
// FUNCTION: 0x005D4CF0
void *SaveGameMessage::Clone()
{
    return new SaveGameMessage(*this);
}

// From src/Messaging/0x005D4D60_SaveGameMessage_GetName.cpp
// FUNCTION: 0x005D4D60
void *SaveGameMessage::GetName()
{
    static ECBase::ECString s_name(L"SaveGameMessage");
    return &s_name;
}

// From src/Messaging/0x005D4DD0_ResumeGameMessage_Clone.cpp
// FUNCTION: 0x005D4DD0
void *ResumeGameMessage::Clone()
{
    return new ResumeGameMessage(*this);
}

// From src/Messaging/0x005D4E40_ResumeGameMessage_GetName.cpp
// FUNCTION: 0x005D4E40
void *ResumeGameMessage::GetName()
{
    static ECBase::ECString s_name(L"ResumeGameMessage");
    return &s_name;
}

// From src/Messaging/0x005D4EB0_LoadExternalSaveMessage_Clone.cpp
// FUNCTION: 0x005D4EB0
void *LoadExternalSaveMessage::Clone()
{
    return new LoadExternalSaveMessage(*this);
}

// From src/App/0x005D4F20_CClientExoApp_SetGUISystem.cpp
// FUNCTION: 0x005D4F20
bool CClientExoApp::SetGUISystem(IGUISystem *sys)
{
    guiSystem = sys;
    return sys->Initialize(g_ClientOptions->attr118.GetValueAddress());
}

// From src/Messaging/0x005D4F50_LoadExternalSaveMessage_GetName.cpp
// FUNCTION: 0x005D4F50
void *LoadExternalSaveMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadExternalSaveMessage");
    return &s_name;
}

// From src/App/0x005D4FC0_CClientExoApp_GetModule.cpp
// FUNCTION: 0x005D4FC0
CCModule *CClientExoApp::GetModule()
{
    CGameObject *obj = 0;
    if (objectArray)
    {
        objectArray->GetGameObject(moduleId, (int *)&obj);
        if (obj != 0)
        {
            return reinterpret_cast<CCModule *>(obj->AsModule());
        }
    }
    return 0;
}

// From src/App/0x005D5000_CClientExoApp_GetCamera.cpp
// FUNCTION: 0x005D5000
void *CClientExoApp::GetCamera()
{
    GameModeController *gmc = gameModeController;
    if (gmc != 0)
    {
        GameMode *mode = gmc->currentModeObject;
        if (mode != 0)
        {
            return mode->cameraRig;
        }
    }
    return 0;
}

// From src/App/0x005D5020_CClientExoApp_GetCameraPosition.cpp
// FUNCTION: 0x005D5020
Math::Vector4f CClientExoApp::GetCameraPosition()
{
    CameraRig *cam = (CameraRig *)GetCamera();
    if (cam != 0)
    {
        return Math::Vector4f(cam->finalPosition.x, cam->finalPosition.y, cam->finalPosition.z);
    }
    return Math::Vector4f(0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x005D5080
int CClientExoApp::LoadModuleResources(const ECBase::ECString & /*moduleName*/)
{
    if (this->graphicsDriver == 0)
    {
        this->InitGraphicsDriver();
        this->graphicsDriver = new GraphicsDriver();
    }
    if (this->projectileManager == 0)
    {
        this->projectileManager = new CProjectileManager();
    }
    if (this->groupHostility == 0)
    {
        this->groupHostility = new GroupHostility();
    }
    ModuleResourceManager *manager = this->moduleResourceManager;
    ECBase::ECString moduleName(manager->loadedModuleName);
    ReplaceModuleText(moduleName, L" ", L"");
    g_tlkTable->LoadTables(moduleName);
    LoadModuleRim(L"moduleglobal.rim", -1);
    LoadModuleRim(L"extradesignerscripts.rim", -1);
    return 1;
}

// From src/App/0x005D5290_CClientExoApp_UnloadModuleResources.cpp
// FUNCTION: 0x005D5290
int CClientExoApp::UnloadModuleResources()
{
    GraphicsDriver *gd = this->graphicsDriver;
    if (gd != 0)
    {
        gd->GraphicsDriver::~GraphicsDriver();
        ::operator delete(gd);
        this->graphicsDriver = 0;
    }
    CProjectileManager *pm = this->projectileManager;
    if (pm != 0)
    {
        delete pm;
        this->projectileManager = 0;
    }
    void *u = moduleSubsystem;
    if (u != 0)
    {
        typedef void(__thiscall * Slot3Fn)(void *, int);
        (*reinterpret_cast<Slot3Fn **>(u))[3](u, 1);
        moduleSubsystem = 0;
    }
    ReleaseRimStr(L"moduleglobal.rim");
    ReleaseRimStr(L"extradesignerscripts.rim");
    ModuleResourceManager *mgr = moduleResourceManager;
    ECBase::ECString name(mgr->loadedModuleName);
    ReplaceAllStr(name, L" ", L"");
    g_tlkTable->UnloadFile(name);
    return 1;
}

// From src/App/0x005D5460_CClientExoApp_UpdateGUI.cpp
// FUNCTION: 0x005D5460
void CClientExoApp::UpdateGUI(float delta, float time)
{
    guiSystem->Update(delta, time, 0);
    GameModeController *gmc = gameModeController;
    if (gmc != 0 && gmc->currentMode != 9)
    {
        FloatyLayer *layer = FloatyLayer::Get();
        layer->Update();
    }
}

// From src/App/0x005D54B0_CClientExoApp_UpdateSound.cpp
// FUNCTION: 0x005D54B0
void CClientExoApp::UpdateSound(float dt)
{
    CCModule *module = GetModule();
    if (module != 0)
    {
        CCArea *area = module->CurrentArea();
        if (area != 0)
        {
            SoundManager *sm = (SoundManager *)SoundManager::Get();
            EclipsePrivate::CContentRenderer *listener = sm->renderer;
            Math::Vector4f pos;
            if (listener != 0)
            {
                pos.x = listener->listenerPosition.x;
                pos.y = listener->listenerPosition.y;
                pos.z = listener->listenerPosition.z;
            }
            else
            {
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.0f;
            }
            area->UpdateTriggersAtListener(&pos);
        }
    }
    GameModeController *gmc = gameModeController;
    ((SoundManager *)SoundManager::Get())->Update(gmc->GetGameMode(), dt);
}

// From src/App/0x005D5540_CClientExoApp_SetWorldClocksStopped.cpp
// FUNCTION: 0x005D5540
void CClientExoApp::SetWorldClocksStopped(bool paused)
{
    if (worldClocksStopped != paused)
    {
        if (paused == true)
        {
            worldTimer->Freeze();
            worldTimer->Advance();
            worldTimer->Advance();
        }
        else
        {
            worldTimer->Advance();
            EC::WorldTimer *t = worldTimer;
            t->previousWorldMicroseconds = t->TotalMicroseconds();
            worldTimer->Unfreeze();
        }
        Animation::AnimationManager *anim = Animation::AnimationManager::Get();
        anim->SetPaused(paused);
        Eclipse::IGraphicsInternal *g = g_graphics;
        Graphics::ISceneInstance *scene = g->GetCurrentScene();
        if (scene != 0)
        {
            Physics::IPhysicsScene *ps = (Physics::IPhysicsScene *)scene->GetPhysicsScene(0);
            if (ps != 0)
            {
                if (paused)
                {
                    ps->Pause();
                }
                else
                {
                    ps->Resume();
                }
            }
        }
        g->SetApplicationTimePaused(paused);
        worldClocksStopped = paused;
    }
}

// From src/App/0x005D5600_CClientExoApp_IsObjectInDialogOrCutscene.cpp
// FUNCTION: 0x005D5600
bool CClientExoApp::IsObjectInDialogOrCutscene(unsigned int objectId)
{
    if (gameModeController != 0)
    {
        GameModeDialog *mode = (GameModeDialog *)(g_clientExoApp->gameModeController->currentModeObject);
        switch (mode->modeNumber)
        {
        case 4:
            return mode->IsParticipant(objectId);
        case 5:
            return static_cast<GameModeCutscene *>(static_cast<GameMode *>(mode))->HasActor(objectId);
        }
    }
    return false;
}

// From src/App/0x005D5640_CClientExoApp_SendShutdownTelemetry.cpp
// FUNCTION: 0x005D5640
void CClientExoApp::SendShutdownTelemetry()
{
    if (EclipseGame::Get() != 0)
    {
        IGUISystem *gui = guiSystem;
        if (gui != 0)
        {
            GUI::GUIScene *src = gui->Scene(0x17);
            if (src != 0)
            {
                ECBase::ECString a;
                void *val = (void *)static_cast<GUI::GUITactics *>(src)->showCount;
                ECBase::ECString::Format(&a, L"%d", val);
                EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43544143, &a, 0);
            }
        }
        ECBase::ECString b;
        ECBase::ECString::Format(&b, L"%u", (void *)pausedTotal);
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x43504155, &b, 0);
        ECBase::ECString c("");
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x53485444, &c, 0);
    }
}

// From src/App/0x005D57C0_CClientExoApp_GetParty.cpp
// FUNCTION: 0x005D57C0
CCParty *CClientExoApp::GetParty()
{
    if (player != 0)
    {
        return player->party;
    }
    return 0;
}

// From src/App/0x005D57E0_CClientExoApp_GetWorldMap.cpp
// FUNCTION: 0x005D57E0
WorldMap *CClientExoApp::GetWorldMap()
{
    WorldMap *result = 0;
    if (GetModule() != 0)
    {
        result = GetModule()->worldMap;
    }
    return result;
}

// From src/App/0x005D5810_CClientExoApp_GetJournal.cpp
// FUNCTION: 0x005D5810
Journal *CClientExoApp::GetJournal()
{
    Journal *result = 0;
    if (GetModule() != 0)
    {
        result = GetModule()->journal;
    }
    return result;
}

// From src/App/0x005D5840_CClientExoApp_GetGameObjectById.cpp
// FUNCTION: 0x005D5840
CGameObject *CClientExoApp::GetGameObjectById(unsigned int id)
{
    int obj = 0;
    unsigned char r = objectArray->GetGameObject(id, &obj);
    unsigned char d = r - DAT_00B59409;
    return (CGameObject *)(d ? 0 : obj);
}

// From src/App/0x005D5870_CClientExoApp_GetItemById.cpp
// FUNCTION: 0x005D5870
CCItem *CClientExoApp::GetItemById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char found = objectArray->GetGameObject(id, reinterpret_cast<int *>(&obj));
    if (found == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FD)
    {
        return (CCItem *)(obj->AsItem());
    }
    return (CCItem *)(0);
}

// From src/App/0x005D58C0_CClientExoApp_GetCreatureById.cpp
// FUNCTION: 0x005D58C0
CCCreature *CClientExoApp::GetCreatureById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FC)
    {
        return obj->GetCreature();
    }
    return 0;
}

// From src/App/0x005D5910_CClientExoApp_GetModuleById.cpp
// FUNCTION: 0x005D5910
CCModule *CClientExoApp::GetModuleById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FA)
    {
        return reinterpret_cast<CCModule *>(obj->AsModule());
    }
    return 0;
}

// From src/App/0x005D5960_CClientExoApp_GetAreaById.cpp
// FUNCTION: 0x005D5960
CCArea *CClientExoApp::GetAreaById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FB)
    {
        return reinterpret_cast<CCArea *>(obj->AsArea());
    }
    return 0;
}

// From src/App/0x005D59B0_CClientExoApp_GetSoundObjectById.cpp
// FUNCTION: 0x005D59B0
CCSoundObject *CClientExoApp::GetSoundObjectById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59404)
    {
        return obj->AsSoundObject();
    }
    return 0;
}

// From src/App/0x005D5A00_CClientExoApp_GetMapObjectById.cpp
// FUNCTION: 0x005D5A00
void *CClientExoApp::GetMapObjectById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59408)
    {
        return obj->AsMapObject();
    }
    return 0;
}

// From src/App/0x005D5A50_CClientExoApp_GetMapLocationById.cpp
// FUNCTION: 0x005D5A50
void *CClientExoApp::GetMapLocationById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59406)
    {
        return obj->AsMapLocation();
    }
    return 0;
}

// From src/App/0x005D5AA0_CClientExoApp_GetTriggerById.cpp
// FUNCTION: 0x005D5AA0
CCTrigger *CClientExoApp::GetTriggerById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FE)
    {
        return obj->AsTrigger();
    }
    return 0;
}

// From src/App/0x005D5AF0_CClientExoApp_GetProjectileById.cpp
// FUNCTION: 0x005D5AF0
CProjectile *CClientExoApp::GetProjectileById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B593FF)
    {
        return reinterpret_cast<CProjectile *>(obj->AsProjectile());
    }
    return 0;
}

// From src/App/0x005D5B40_CClientExoApp_GetPlaceableById.cpp
// FUNCTION: 0x005D5B40
CCPlaceable *CClientExoApp::GetPlaceableById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59400)
    {
        return obj->AsPlaceable();
    }
    return 0;
}

// From src/App/0x005D5B90_CClientExoApp_GetAreaOfEffectObjectById.cpp
// FUNCTION: 0x005D5B90
void *CClientExoApp::GetAreaOfEffectObjectById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->objectType == DAT_00B59401)
    {
        return obj->AsAreaOfEffectObject();
    }
    return 0;
}

template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int id);

template <>
bool SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int id);

template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::FindMember(unsigned int id);

template <> void *ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void *array, unsigned int index);

// From src/App/0x005D5BE0_CClientExoApp_GetObjectById.cpp
// FUNCTION: 0x005D5BE0
CCObject *CClientExoApp::GetObjectById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0)
    {
        return obj->AsObject();
    }
    return 0;
}

// From src/App/0x005D5C20_CClientExoApp_GetItemPossessorById.cpp
// FUNCTION: 0x005D5C20
ItemPossessor *CClientExoApp::GetItemPossessorById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0)
    {
        return static_cast<ItemPossessor *>(obj->GetItemContainer());
    }
    return 0;
}

// From src/App/0x005D5C60_CClientExoApp_GetWayPointById.cpp
// FUNCTION: 0x005D5C60
void *CClientExoApp::GetWayPointById(unsigned int id)
{
    CGameObject *obj = 0;
    unsigned char r = objectArray->GetGameObject(id, (int *)&obj);
    if (r == DAT_00B59409 && obj != 0)
    {
        return obj->AsWayPoint();
    }
    return 0;
}

// The frame timer's step, read through an inline accessor (the timer pointer
// is loaded into ecx before the vftable).
static __forceinline float FrameDeltaSeconds(EclipseGame *game)
{
    return game->timerB4->GetDeltaSeconds();
}

// From src/App/0x005D5CA0_CClientExoApp_GetControlledCreatureId.cpp
// FUNCTION: 0x005D5CA0
int CClientExoApp::GetControlledCreatureId()
{
    if (player != 0)
    {
        return player->controlledId;
    }
    return -1;
}

// From src/App/0x005D5CC0_CClientExoApp_GetControlledCreature.cpp
// FUNCTION: 0x005D5CC0
CCCreature *CClientExoApp::GetControlledCreature()
{
    return GetCreatureById(GetControlledCreatureId());
}

// From src/App/0x005D5CD0_CClientExoApp_GetControlledCreatureAreaId.cpp
// FUNCTION: 0x005D5CD0
unsigned int CClientExoApp::GetControlledCreatureAreaId()
{
    unsigned int r = 0xffffffff;
    CCCreature *c = GetControlledCreature();
    if (c != 0)
    {
        r = c->areaId;
    }
    return r;
}

// From src/World/0x005D6D90_ModuleInfo_ModuleInfo.cpp

// From src/App/0x005D5CF0_CClientExoApp_BuildModuleFolder.cpp
// FUNCTION: 0x005D5CF0
ECBase::ECString CClientExoApp::BuildModuleFolder(const ECBase::ECString &alias, int module)
{
    ECBase::ECString result;
    ModuleResourceManager *m = moduleResourceManager;
    if (m != 0)
    {
        result = BuildModulePath(m->loadedModuleName, module);
        if (alias != L"")
        {
            result.append(ECFileAccess::Aliases::Get()->Find(alias));
        }
        else
        {
            result.append(L"\\");
        }
    }
    return result;
}

// FUNCTION: 0x005D5DD0
ECBase::ECString CClientExoApp::BuildPackageFolder(const ECBase::ECString &package, const ECBase::ECString &alias)
{
    ECBase::ECString path = Resources::BuildPackagePath(package);
    if (alias.size() != 0)
        path.append(ECFileAccess::Aliases::Get()->Find(alias));
    else
        path.append(L"\\");
    return path;
}

// From src/App/0x005D5E70_CClientExoApp_GetGameMode.cpp
// FUNCTION: 0x005D5E70
int CClientExoApp::GetGameMode()
{
    if (gameModeController != 0)
    {
        return gameModeController->GetGameMode();
    }
    return -1;
}

// From src/App/0x005D5E90_CClientExoApp_SetGameMode.cpp
// FUNCTION: 0x005D5E90
void CClientExoApp::SetGameMode(int mode, int force, void *data)
{
    gameModeController->SetGameMode(mode, force, static_cast<GameModeData *>(data));
}

extern const unsigned int DAT_00AF0444;

extern const unsigned int DAT_00AF0458;

// From src/App/0x005D5EA0_CClientExoApp_GetLoadingData.cpp
// FUNCTION: 0x005D5EA0
void *CClientExoApp::GetLoadingData()
{
    GameModeLoading *info = static_cast<GameModeLoading *>(gameModeController->modes[9]);
    if (info != 0)
    {
        return info->state;
    }
    return 0;
}

// From src/App/0x005D5EC0_CClientExoApp_AutosaveAndWaitForLoading.cpp
// FUNCTION: 0x005D5EC0
void CClientExoApp::AutosaveAndWaitForLoading()
{
    static const float s_updateSeconds = 999.0f;
    SaveGameMessage msg;
    msg.slot = -1;
    msg.kind = 1;
    msg.name.Assign(L"");
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    GameModeController *gmc = g_clientExoApp->gameModeController;
    GameMode *mode = gmc->modes[9];
    gmc->Update(s_updateSeconds);
    while (!mode->IsFinished())
    {
        GameModeController *c = g_clientExoApp->gameModeController;
        c->Update(s_updateSeconds);
    }
}

// FUNCTION: 0x005D5FD0
void CClientExoApp::SendResumeGame()
{
    g_clientExoApp->playStartupMovies = 1;
    ResumeGameMessage msg;
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}

// From src/App/0x005D6060_CClientExoApp_SendLoadExternalSave.cpp
// FUNCTION: 0x005D6060
void CClientExoApp::SendLoadExternalSave(void *path)
{
    CClientExoApp *app = g_clientExoApp;
    app->playStartupMovies = 1;
    LoadExternalSaveMessage msg;
    msg.name = *static_cast<const ECBase::ECString *>(path);
    SaveLoadProxy *proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
}

// FUNCTION: 0x005D6110
void *GUIDialogResultMessage::Clone()
{
    return new GUIDialogResultMessage(*this);
}

// FUNCTION: 0x005D6180
void *GUIDialogResultMessage::GetName()
{
    static ECBase::ECString s_name(L"GUIDialogResultMessage");
    return &s_name;
}

// From src/Messaging/0x005D6210_LoadModuleSkipUnauthorizedMessage_Clone.cpp
// FUNCTION: 0x005D6210
void *LoadModuleSkipUnauthorizedMessage::Clone()
{
    return new LoadModuleSkipUnauthorizedMessage(*this);
}

// From src/Messaging/0x005D6280_LoadModuleSkipUnauthorizedMessage_GetName.cpp
// FUNCTION: 0x005D6280
void *LoadModuleSkipUnauthorizedMessage::GetName()
{
    static ECBase::ECString s_name(L"LoadModuleSkipUnauthorizedMessage");
    return (void *)&s_name;
}

// FUNCTION: 0x005D62F0 SmartData::Attribute<unsigned int,ExplicitObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005D6330 SmartData::Attribute<unsigned int,ExplicitObjectIDMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005D6390 ECBase::ECDynArray<SaveGame::AddInNames>::operator[]

// FUNCTION: 0x005D6400
template <> void *ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(void *array, unsigned int index)
{
    static ECBase::ECString s_name;
    ((ECBase::ECString *)&s_name)->IntToWide(index);
    return &s_name;
}

static inline void SetPlatformWindowTitle(Eclipse::IPlatform *platform, const wchar_t *title);
static inline CCArea *GetAreaForControlledCreature(CClientExoApp *app);
static inline CCObject *LookupAppObject(unsigned int id);
static inline Messages::ClassInfo *GetAppStaticClassInfo();

// FUNCTION: 0x005D64E0
void __fastcall CTlkTable::CreateGlobal(CClientExoApp *)
{
    g_tlkTable = new CTlkTable();
    {
        ECBase::ECString core(L"Core");
        g_tlkTable->LoadTables(core);
    }
    if (EclipseGame::Get() != 0)
    {
        Eclipse::IPlatform *obj = EclipseGame::Get()->platform;
        if (obj != 0)
        {
            LocString s(0x63788);
            if (s.EnsureResolved() != 0)
            {
                char *txt = (char *)s.GetText();
                const wchar_t *lp;
                if (*(unsigned int *)(txt + 0x18) >= 8)
                {
                    lp = *(const wchar_t **)(txt + 4);
                }
                else
                {
                    lp = (const wchar_t *)(txt + 4);
                }
                SetPlatformWindowTitle(obj, lp);
            }
        }
    }
}

// FUNCTION: 0x005D6610
void CClientExoApp::UpdateSoundListener()
{
    ListenerFrame f;
    f.pos.x = 0.0f;
    f.pos.y = 0.0f;
    f.pos.z = 0.0f;

    int mode = gameModeController->GetGameMode();
    if (mode == 9 || mode == 8 || mode == -1)
    {
        SoundManager::Get()->SetListenerPosition(&f.pos.x, 0);
        goto flush;
    }
    else
    {
        if (mode == 5 || mode == 4)
        {
            goto flush;
        }

        f.vel.x = 0.0f;
        f.vel.y = 0.0f;
        f.vel.z = 0.0f;
        f.orient.x = 0.0f;
        f.orient.y = 0.0f;
        f.orient.z = 0.0f;
        f.orient.w = 1.0f;
        bool moved = false;

        CameraRig *cam = static_cast<CameraRig *>(GetCamera());
        if (cam != 0)
        {
            *(__m128 *)&f.pos = cam->finalPosition.v;
            if (mode != 6 && mode != 12)
            {
                CCCreature *creature = GetControlledCreature();
                if (creature != 0)
                {
                    *(__m128 *)&f.vel = creature->position.v;
                    f.vel.z = f.vel.z + 1.7999999523162842;
                    moved = true;
                }
            }
            f.orient.x = cam->orientation.x;
            f.orient.y = cam->orientation.y;
            f.orient.z = cam->orientation.z;
            f.orient.w = cam->orientation.w;
            SoundManager::Get()->SetListenerOrientationFromQuat(&f.orient.x);
        }
        SoundManager::Get()->SetListenerPosition(&f.pos.x, moved ? &f.vel.x : 0);
    }
flush:
    SoundManager::Get()->FlushListenerPosition();
}

// From src/App/0x005D6740_CClientExoApp_SetPaused.cpp
// FUNCTION: 0x005D6740
void CClientExoApp::SetPaused(bool paused, bool param2)
{
    if (pausedFlag.Get() == paused)
    {
        return;
    }
    if (!paused)
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m != 0)
        {
            m = g_clientExoApp->GetModule();
            TutorialControl *tc = m->field_0x498;
            if (tc != 0 && tc->trainingMode != 0)
            {
                int ev = tc->waitEventKind;
                if (ev != 0x42d || param2 == paused)
                {
                    tc->RefreshPopup();
                    return;
                }
                tc->SendEvent(0x42d, 0);
            }
        }
    }
    SetWorldClocksStopped(paused);
    gameModeController->OnPausedChanged(paused);
    if (paused)
    {
        GameModeController *controller = gameModeController;
        int mode = controller->currentMode;
        if (mode == 1 || mode == 0 || mode == 2 || mode == 4 || mode == 5)
        {
            {
                PlayPauseDucking(L"audio_categories/ducking/OnGamePause");
            }
        }
        if (mode == 3)
        {
            {
                SoundManager::Get()->SetCategoryPaused(L"VOambient", true);
            }
            {
                SoundManager::Get()->SetCategoryPaused(L"VOconversation", true);
            }
            {
                SoundManager::Get()->SetCategoryPaused(L"VOnarration", true);
            }
        }
    }
    else
    {
        {
            StopPauseDucking(L"audio_categories/ducking/OnGamePause");
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOambient", false);
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOconversation", false);
        }
        {
            SoundManager::Get()->SetCategoryPaused(L"VOnarration", false);
        }
    }
    pausedFlag.Set(paused);
    secondPausedFlag.Set(param2);
    if (paused)
    {
        if (param2)
            pausedSince = GetTickCount();
    }
    else if (pausedSince != 0)
    {
        pausedTotal += GetTickCount() - pausedSince;
    }
}

// From src/App/0x005D6A50_CClientExoApp_UnloadModule.cpp
// FUNCTION: 0x005D6A50
void CClientExoApp::UnloadModule()
{
    CCModule *module = GetModule();
    if (module == 0)
    {
        return;
    }
    guiSystem->Unload();
    delete module;
    moduleId = 0xffffffff;
    aiMaster->ClearEvents();
    if (objectArray == 0)
    {
        moduleResourceManager->Clear();
    }
    UnloadModuleResources();
    GroupHostility *gh = groupHostility;
    if (gh != 0)
    {
        delete gh;
        groupHostility = 0;
    }
    if (GetLoadingData() != 0)
    {
        if (static_cast<GameModeLoadingState *>(GetLoadingData())->loadedFromSave != 0)
        {
            goto skip;
        }
    }
    {
        SaveGame *sg = saveGame;
        if (sg != 0)
        {
            sg->~SaveGame();
            ::operator delete(sg);
            saveGame = 0;
        }
    }
skip:
    AbilityChains::Clear();
    Animation::AnimationManager *am = Animation::AnimationManager::Get();
    am->FlushCache();
    GameMode::SendTimeInModesTelemetry();
}

// From src/App/0x005D6B30_CClientExoApp_GetControlledCreatureArea.cpp
// FUNCTION: 0x005D6B30
CCArea *CClientExoApp::GetControlledCreatureArea()
{
    return GetAreaForControlledCreature(this);
}

// From src/App/0x005D6B50_CClientExoApp_RunScriptOnControlledCreature.cpp
// FUNCTION: 0x005D6B50
bool CClientExoApp::RunScriptOnControlledCreature(ECBase::ECString *scriptName)
{
    int attr = -1;
    bool result = false;
    ECBase::ECString local(*scriptName);
    CCCreature *obj = GetControlledCreature();
    int flag;
    if (obj != 0)
    {
        attr = (int)obj->CGameObject_data.Get();
        flag = 1;
        CCArea *area = obj->Area();
        if (area == 0)
        {
            flag = 0;
        }
    }
    else
    {
        flag = 0;
    }
    int r = g_VirtualMachine->RunScript(&local, attr, flag, -1);
    if (r == 1)
    {
        result = true;
    }
    return result;
}

// From src/App/0x005D6C20_CClientExoApp_RemakeTreeBounds.cpp
// FUNCTION: 0x005D6C20
void CClientExoApp::RemakeTreeBounds()
{
    CreatureArea *area = (CreatureArea *)GetControlledCreatureArea();
    if (area != 0)
    {
        EC::ChunkManager *cm = area->chunkManager;
        if (cm != 0)
        {
            cm->RemakeTreeBounds();
        }
    }
}

// From src/App/0x005D6C40_CClientExoApp_RaiseModulePresave.cpp
// FUNCTION: 0x005D6C40
void CClientExoApp::RaiseModulePresave()
{
    CCCreature *creature = player->GetControlledCreature();
    if (creature != 0)
    {
        CScriptEvent *ev = new CScriptEvent();
        ev->type = 0x3e;
        ev->creator = creature->CGameObject_data.Get();
        if (aiMaster != 0)
        {
            if (GetModule() != 0)
            {
                CCModule *m = GetModule();
                aiMaster->DeliverNow(player->playerId, m->CGameObject_data.Get(), 10, ev);
            }
        }
    }
}

// From src/App/0x005D6610_CClientExoApp_UpdateSoundListener.cpp
// FUNCTION: 0x005D6D10
void CClientExoApp::RefreshAreaCreatureLightSubsets(CCArea *area)
{
    if (area != 0)
    {
        int count = area->creatures.size();
        for (int i = 0; (unsigned int)i < (unsigned int)count; ++i)
        {
            CCCreature *c = GetCreatureById(area->creatures[i]);
            if (c != 0)
            {
                c->UpdateLightSubsetIndex();
            }
        }
    }
}

// From src/App/0x005D6D10_CClientExoApp_RefreshAreaCreatureLightSubsets.cpp
// FUNCTION: 0x005D6D90
ModuleInfo::ModuleInfo(const ECBase::ECString &name, const ECBase::ECString &displayName,
                       const ECBase::ECString &description)
    : name(name), displayName(displayName), description(description)
{
    AddNamedMember(L"Name", &this->name);
    AddNamedMember(L"DisplayName", &this->displayName);
    AddNamedMember(L"Description", &this->description);
}

// From src/World/0x005D6F90_ModuleInfo_ModuleInfo.cpp
// FUNCTION: 0x005D6F90 ModuleInfo::~ModuleInfo

template <>
inline __declspec(noinline) std::pair<std::list<ECFileAccess::DirectoryEntry>::iterator, bool>::pair()
    : first(), second()
{
}

// FUNCTION: 0x005D7010
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::FindMember(unsigned int id)
{
    CCObject *object = LookupAppObject(id);
    if (object != 0)
    {
        return static_cast<IAttribute *>(object);
    }
    return &SmartData::g_nullAttribute;
}

// FUNCTION: 0x005D7040
template <>
bool SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                          SmartData::ObserverNotification>::HasMember(unsigned int id)
{
    return LookupAppObject(id) != 0;
}

// FUNCTION: 0x005D7060
template <>
void *SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup, SmartData::InternalStorage,
                           SmartData::ObserverNotification>::GetMemberName(unsigned int id)
{
    return ExplicitObjectIDMemberLookup<unsigned int>::GetMemberName(&id, id);
}

typedef ECBase::ECList<ECFileAccess::DirectoryEntry> AppDirectoryList;

// FUNCTION: 0x005D7080 ECBase::ECList<?>::front
template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *AppDirectoryList::front(Cursor *cursor)
{
    if (empty())
    {
        cursor->second = false;
        return &defaultValue;
    }
    cursor->first = begin();
    cursor->second = true;
    return &*cursor->first;
}

// FUNCTION: 0x005D7180
void CClientExoApp::ShutdownGame()
{
    if (g_clientExoApp != 0)
    {
        IGUISystem *gui = g_clientExoApp->guiSystem;
        if (gui != 0)
        {
            gui->CloseScene(0x2d);
            gui->CloseScene(0x1e);
        }
    }
    if (g_tlkTable != 0)
    {
        ((Messages::Observer *)((char *)g_tlkTable + 8))->StopObserving(moduleResourceManager);
        UnloadTlkFile(L"Core");
    }
    if (gameModeController != 0)
    {
        gameModeController->Shutdown();
    }
    UnloadModule();
    RemoveTokenRoot(L"Objects");
    ClearTokenObject(L"Player");
    if (player != 0)
    {
        delete player;
        player = 0;
    }
    if (g_rules != 0)
    {
        delete g_rules;
        g_rules = 0;
    }
    if (objectArray != 0)
    {
        delete objectArray;
        objectArray = 0;
    }
    if (clientVirtualMachineCommands != 0)
    {
        delete clientVirtualMachineCommands;
        clientVirtualMachineCommands = 0;
    }
    if (g_pVirtualMachine != 0)
    {
        delete g_pVirtualMachine;
        g_pVirtualMachine = 0;
    }
    if (scriptCommands != 0)
    {
        delete scriptCommands;
        scriptCommands = 0;
    }
    if (netLayer != 0)
    {
        netLayer->EndSession();
        netLayer->CloseUdpSockets(g_udpNetworkHandle);
        netLayer->Shutdown();
        if (netLayer != 0)
        {
            delete netLayer;
        }
        netLayer = 0;
    }
    if (world != 0)
    {
        delete world;
        world = 0;
    }
    Pathfinding::World::DestroyInstance();
    pathfindingWorld = 0;
    if (moduleResourceManager != 0)
    {
        moduleResourceManager->UnloadModuleResources();
        if (moduleResourceManager != 0)
        {
            delete moduleResourceManager;
        }
        moduleResourceManager = 0;
    }
    if (gameModeController != 0)
    {
        gameModeController->DestroyModes();
        if (gameModeController != 0)
        {
            delete gameModeController;
        }
        gameModeController = 0;
    }
    if (nameRegistry != 0)
    {
        NameRegistry *n = nameRegistry;
        n->~NameRegistry();
        ::operator delete(n);
        nameRegistry = 0;
    }
    if (clientAIMaster != 0)
    {
        ClientAIMaster *c = clientAIMaster;
        c->~ClientAIMaster();
        ::operator delete(c);
        clientAIMaster = 0;
    }
    if (aiMaster != 0)
    {
        AIMaster *a = aiMaster;
        a->~AIMaster();
        ::operator delete(a);
        aiMaster = 0;
    }
    if (groupHostility != 0)
    {
        GroupHostility *g = groupHostility;
        g->~GroupHostility();
        ::operator delete(g);
        groupHostility = 0;
    }
    if (saveLoadProxy != 0)
    {
        ClearTokenObject(L"SaveLoad");
        if (saveLoadProxy != 0)
        {
            delete saveLoadProxy;
        }
        saveLoadProxy = 0;
    }
    if (screenFade != 0)
    {
        screenFade->Release();
        if (screenFade != 0)
        {
            delete screenFade;
        }
        screenFade = 0;
    }
    if (worldTimer != 0)
    {
        delete worldTimer;
        worldTimer = 0;
    }
}

// FUNCTION: 0x005D7560
bool CClientExoApp::FrameUpdate()
{
    if (!pausedFlag.Get())
        worldTimer->Advance();
    float dt = FrameDeltaSeconds(EclipseGame::Get());
    UpdateSoundListener();
    if (gameModeController)
        gameModeController->Update(dt);
    CameraRig *cam = static_cast<CameraRig *>(GetCamera());
    Math::Vector4f pos;
    pos.x = cam->finalPosition.x;
    pos.y = cam->finalPosition.y;
    pos.z = cam->finalPosition.z;
    Quaternion orient;
    orient.x = cam->orientation.x;
    orient.y = cam->orientation.y;
    orient.z = cam->orientation.z;
    orient.w = cam->orientation.w;
    float *shake = static_cast<float *>(cam->GetShakeOffset());
    Quaternion rotation;
    {
        Quaternion shaken;
        Quaternion::Multiply(&rotation,
                             *Quaternion::Multiply(&shaken, orient,
                                                   Quaternion::FromYawPitchRoll((float)(shake[0] * 50.0),
                                                                                (float)(shake[1] * 50.0), 0.0f)),
                             Quaternion::FromYawPitchRoll(0.0f, 90.0f, 0.0f));
    }
    {
        Quaternion conjugate;
        rotation = *rotation.Conjugate(&conjugate);
    }
    Graphics::ICamera *renderer = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    if (renderer)
    {
        renderer->SetPositionOrientation(&pos.x, &rotation.x);
        renderer->SetFieldOfView((float)(cam->fieldOfViewDegrees * 0.017453279346227646));
        renderer->SetVec120(static_cast<float *>(cam->GetShakeOffset()));
        if (GetGameMode() == 5 || GetGameMode() == 4)
            renderer->SetFloat138(0.0f);
        else if (cam->HasOrbit())
            renderer->SetFloat138(1.0f - cam->zoom);
    }
    UpdateSound(dt);
    float scaleDt = dt;
    if (worldTimer->GetDeltaSeconds() == 0.0f)
        scaleDt = 0.0f;
    timeScale.Advance(scaleDt);
    float scale = timeScale.current;
    if (scale >= 0.0f)
        worldTimer->timeScale = scale;
    Animation::AnimationManager::Get()->SetTimeScale(static_cast<double>(scale));
    Math::Vector4f origin = GetCameraPosition();
    Physics::PhysicsManager::Get()->SetDebugRenderOrigin(&origin.v);
    reinterpret_cast<SmartData::TokenStringObserver *>(SmartData::TokenManager::Get())->UpdateAll(dt);
    return false;
}

template <> inline __declspec(noinline) ECFileAccess::DirectoryEntry *AppDirectoryList::GetNext(Cursor *cursor)
{
    if (cursor->second)
    {
        ++cursor->first;
        if (cursor->first == end())
        {
            cursor->second = false;
        }
        else
        {
            return &*cursor->first;
        }
    }
    return &defaultValue;
}

// From src/App/0x005D7180_CClientExoApp_ShutdownGame.cpp
// FUNCTION: 0x005D7840
ModuleInfo *CClientExoApp::LoadModuleInfoFromCif(const ECBase::ECString &path, ECBase::ECString name)
{
    ModuleInfo *result = 0;
    ECBase::ECString filename(name);
    filename.RemoveInvalidCharacters(true, false, false);
    filename.append(L".cif");

    ECFileAccess::FileAccess *file =
        new ECFileAccess::FileAccess(path + L"\\" + name + L"\\" + filename, DAT_00AF0444, DAT_00AF0458, 2);
    if (!file || file->handle == INVALID_HANDLE_VALUE)
    {
        filename.Assign(L"campaign.cif");
        delete file;
        file = new ECFileAccess::FileAccess(path + L"\\" + name + L"\\" + filename, DAT_00AF0444, DAT_00AF0458, 2);
    }

    if (file != 0)
    {
        if (file->handle != INVALID_HANDLE_VALUE)
        {
            unsigned int size = file->Size();
            void *data = ::operator new(size);
            if (file->Read(data, 1, size) == size)
            {
                Gff4::ImageView image(data, size);
                if (image.IsValid())
                {
                    ECBase::ECString language(*g_ClientOptions->attr118.GetValueAddress());
                    language = language.ToUpperAscii();
                    unsigned int titleId = 0;
                    unsigned int descId = 0;
                    if (language == L"EN-US")
                    {
                        titleId = 0x42d2;
                        descId = 0x42db;
                    }
                    else if (language == L"FR-FR")
                    {
                        titleId = 0x42d3;
                        descId = 0x42dc;
                    }
                    else if (language == L"DE-DE")
                    {
                        titleId = 0x42d4;
                        descId = 0x42dd;
                    }
                    else if (language == L"PL-PL")
                    {
                        titleId = 0x42d5;
                        descId = 0x42de;
                    }
                    else if (language == L"RU-RU")
                    {
                        titleId = 0x42d6;
                        descId = 0x42df;
                    }
                    else if (language == L"IT-IT")
                    {
                        titleId = 0x42d7;
                        descId = 0x42e0;
                    }
                    else if (language == L"ES-ES")
                    {
                        titleId = 0x42d8;
                        descId = 0x42e1;
                    }
                    else if (language == L"HU-HU")
                    {
                        titleId = 0x42d9;
                        descId = 0x42e2;
                    }
                    else if (language == L"CS-CZ")
                    {
                        titleId = 0x42da;
                        descId = 0x42e3;
                    }

                    ECBase::ECString display;
                    ECBase::ECString description;
                    if (titleId != 0)
                    {
                        Gff4::StructReader root;
                        display = static_cast<Gff4::StructReader *>(image.GetRootStructReader(&root))
                                      ->ReadWStringById(titleId, ECBase::ECString());
                    }
                    if (descId != 0)
                    {
                        Gff4::StructReader root;
                        description = static_cast<Gff4::StructReader *>(image.GetRootStructReader(&root))
                                          ->ReadWStringById(descId, ECBase::ECString());
                    }
                    if (display.empty())
                    {
                        display = name;
                    }
                    result = new ModuleInfo(name, display, description);
                }
            }
            ::operator delete(data);
        }
        delete file;
    }
    return result;
}

// From src/App/0x005D7FC0_CClientExoApp_BeginSave.cpp
// FUNCTION: 0x005D7FC0
bool CClientExoApp::BeginSave(int slot, int kind, void *name, unsigned int flag)
{
    if (saveGame == 0)
    {
        NewSaveGame();
    }
    *reinterpret_cast<unsigned __int64 *>(saveGame) = Clock::Microseconds();
    RaiseModulePresave();
    void *data = new GameModeLoadingData(3, slot, kind, name, (void *)flag);
    SetGameMode(9, 1, data);
    return true;
}

// From src/App/0x005D81C0_CClientExoApp_SetTimeScale.cpp
// FUNCTION: 0x005D81C0
void CClientExoApp::SetTimeScale(float target, float duration, unsigned int id)
{
    if (id != 0xffffffff && !timeScaleHolds.VectorContains(id))
    {
        return;
    }
    timeScale.from = timeScale.current;
    timeScale.to = target;
    timeScale.duration = duration;
    timeScale.elapsed = 0.0f;
    if (duration > 0.0f)
    {
        double c = timeScale.current;
        *(volatile unsigned char *)&timeScale.active = 1;
        timeScale.current = (float)c;
        return;
    }
    timeScale.current = target;
    timeScale.active = 0;
}

// From src/App/0x005D8240_CClientExoApp_ReleaseTimeScale.cpp
// FUNCTION: 0x005D8240
void CClientExoApp::ReleaseTimeScale(unsigned int id)
{
    if (timeScaleHolds.VectorContains(id))
    {
        timeScaleHolds.RemoveValue(id);
        if (timeScaleHolds.empty())
        {
            SetTimeScale(1.0f, 0.0f, -1);
        }
    }
}

// From src/Resources/0x005D8290_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005D8290
RIMTreeManager::~RIMTreeManager()
{
    Clear();
}

// FUNCTION: 0x005D83A0 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x005D8420
template <>
void *SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ModuleInfo *> >::GetMemberName(
    ECBase::ECDynArray<ModuleInfo *> *array, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}

// FUNCTION: 0x005D84A0 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x005D84C0 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x005D84F0
template <> void *SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> >::GetValue()
{
    ModuleInfo **p = view->GetOrDefault(index);
    if (*p != 0)
        return (void *)((char *)*p + 0x1c);
    return (void *)0;
}

// FUNCTION: 0x005D8530 SmartData::Attribute<ECBase::ECDynArray<?*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::FindMember

bool IsLogSuppressed();

void ProfileLoadTag(int);

static __forceinline void LogInitializeStep(int line, const wchar_t *message)
{
    if (!IsLogSuppressed() && EngineServices::Get())
        ECLog::Log(static_cast<ECLog *>(EngineServices::GetLog()), L".\\cexoapp.cpp", line, 0x16, message);
}

static __forceinline void RegisterTokenRoot(const ECBase::ECString &name, void *root)
{
    SmartData::TokenManager *tm = SmartData::TokenManager::Get();
    unsigned int hash = Crc32Wide(name.c_str(), name.size());
    tm->SetRoot(hash, root);
    tm->tokens.SetMemberName((void *)&name, hash);
}

// CVirtualMachine's constructor takes its three extensions by address.
static __forceinline ECBase::ECString *Extension(const ECBase::ECString &extension)
{
    return const_cast<ECBase::ECString *>(&extension);
}

// FUNCTION: 0x005D8BB0 AddInRecord::operator=

// From src/App/0x005D8E50_CClientExoApp_ResetTimeScale.cpp
// FUNCTION: 0x005D8E50
void CClientExoApp::ResetTimeScale()
{
    timeScaleHolds.Clear(0);
    SetTimeScale(1.0f, 0.0f, -1);
}

// FUNCTION: 0x005D8E80 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x005D8FD0 AddInRecord::AddInRecord

// From src/App/0x005D9340_CClientExoApp_CClientExoApp.cpp
// FUNCTION: 0x005D9340
CClientExoApp::~CClientExoApp()
{
    moduleInfos.GetValueAddress()->DeleteAll(false);
    moduleInfos.NotifyObservers();
    SaveGame *sg = saveGame;
    if (sg != 0)
    {
        sg->~SaveGame();
        ::operator delete(sg);
        saveGame = 0;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
void GameModeData::FreeContents()
{
}

int GameModeData::vf18()
{
    return 0;
}

void LoadExternalSaveMessage::vf1C(int, int)
{
}

void LoadExternalSaveMessage::vf20(int, int, int, int)
{
}

void ResumeGameMessage::vf28(int)
{
}

void ResumeGameMessage::vf1C(int, int)
{
}

void ResumeGameMessage::vf24(int, int)
{
}

void ResumeGameMessage::vf20(int, int, int, int)
{
}

// FindNode calls empty() out of line (0x0086BEE0, folded with std::vector<void*>::empty).
template __declspec(noinline) bool std::vector<RIMTree *>::empty() const;

void RimLoadedMessage::vf1C(int, int)
{
}

void RimUnloadedMessage::vf1C(int, int)
{
}

void RimLoadedMessage::vf20(int, int, int, int)
{
}

void RimUnloadedMessage::vf20(int, int, int, int)
{
}

void RimLoadedMessage::vf24(int, int)
{
}

void RimUnloadedMessage::vf24(int, int)
{
}

void RimLoadedMessage::vf28(int)
{
}

void RimUnloadedMessage::vf28(int)
{
}

void LoadExternalSaveMessage::vf24(int, int)
{
}

void LoadExternalSaveMessage::vf28(int)
{
}

// Read: the exe has one body for every message that reads a single string; the linker folds this with
// GUI::GoToCodexMessage::Read (0x006092D0), the only copy the address library names.
void LoadExternalSaveMessage::Read(void *stream)
{
    static_cast<Messages::DataStream *>(stream)->ReadString(&name);
}

// the exe folds this body with 0x0061A920
void GUIDialogResultMessage::Read(void *stream)
{
    Messages::DataStream *input = static_cast<Messages::DataStream *>(stream);
    input->ReadInt32(&result);
    input->ReadString(&text);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void SaveGameMessage::vf28(int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf1C(int, int)
{
}

// the exe folds this trivial body with Stub::NoOp_8 (0x00738C90)
void SaveGameMessage::vf24(int, int)
{
}

// the exe folds this trivial body with bytes c21000cccccc (0x0041D430)
void SaveGameMessage::vf20(int, int, int, int)
{
}

// folded in the exe with Stub::ClearDword_0x0 (0x00451780)
__declspec(noinline) ResourceSlot::ResourceSlot() throw() : ptr(0)
{
}

// Folded default constructor (0x00451780): initializes resource to null.
Resources::Resources()
{
    resource = 0;
}

// Folded with every other "store the argument at [this]" constructor (0x008C9290).
Resources::Resources(Resource *raw)
{
    resource = raw;
}

// From src/App/0x005D94E0_CClientExoApp_GetClassInfo.cpp
// FUNCTION: 0x005D94E0
Messages::ClassInfo *CClientExoApp::GetClassInfo()
{
    return GetAppStaticClassInfo();
}

// FUNCTION: 0x005D9540 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// From src/App/0x005D95C0_CClientExoApp_LoadModule.cpp
// FUNCTION: 0x005D95C0
int CClientExoApp::LoadModule(ECBase::ECString name, unsigned int a8)
{
    ECBase::ECString originalName(name);
    if (EclipseGame::Get() != 0)
    {
        OnlineFeatures *features = EclipseGame::Get()->GetOnlineFeatures();
        if (&features->dadm != 0 && !features->dadm.LastContentOperationSucceeded())
        {
            OnlineFeatures *features2 = EclipseGame::Get()->GetOnlineFeatures();
            if (features2->prcGuiShared != 0)
            {
                features2->prcGuiShared->ShowDialogBoxOk(0x62a7d);
            }
            return 0;
        }
        EclipseGame::Get()->GetOnlineFeatures()->UnlockPendingErfSources();
    }

    ECBase::ECString path;
    ECBase::ECString filename(name);
    filename.RemoveInvalidCharacters(true, false, false);
    filename.append(L".cif");

    {
        path = ECFileAccess::Aliases::Get()->Path(BuildModulePath(name, 1) + L"\\" + filename);
    }
    ECFileAccess::FileAccess *file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, 2);
    if (file == 0 || file->handle == INVALID_HANDLE_VALUE)
    {
        if (file != 0)
        {
            delete file;
        }
        path = ECFileAccess::Aliases::Get()->Path(BuildModulePath(name, 0) + L"\\" + filename);
        file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, 2);
    }
    if (file == 0 || file->handle == INVALID_HANDLE_VALUE)
    {
        if (file != 0)
        {
            delete file;
        }
        name.Assign(L"campaign.cif");
        path = ECFileAccess::Aliases::Get()->Path(BuildModulePath(name, 0) + L"\\" + filename);
        file = new ECFileAccess::FileAccess(path, DAT_00AF0444, DAT_00AF0458, 2);
    }

    if (file == 0 || file->handle == INVALID_HANDLE_VALUE)
    {
        if ((unsigned char)a8 != 0)
        {
            ECBase::ECDynArray<SaveGame::AddInNames> addIns(0);
            SaveGame *sg = g_clientExoApp->saveGame;
            sg->LoadAddInNames(&addIns);
            for (unsigned int i = 0; i < addIns.InlineSize(); ++i)
            {
                if (addIns[i].first == originalName)
                {
                    originalName = addIns[i].second;
                    break;
                }
            }
        }

        ECBase::ECString msg;
        ECBase::ECString::Format(&msg, LocString(0x590b9).GetText()->c_str(), originalName.c_str());
        PopupData popup;
        popup.first.AssignText(msg);
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76c);
        popup.slots[0].Assign(L"CClientExoApp.GUIDialogResult");
        if (guiSystem != 0)
        {
            static_cast<GUI::DragonAgeGUISystem *>(guiSystem)->ShowPopup(&popup);
        }
        if (file != 0)
        {
            delete file;
        }
        return 0;
    }

    if ((unsigned char)a8 != 0)
    {
        if (!addInWarningAccepted)
        {
            if (EclipseGame::Get()->GetAddInManager()->ClassifyAddInFiles(&v278, &v258, &v268, &v288) == 0)
            {
                PopupData popup;
                ECBase::ECString text;
                if (v288.size() > 0)
                {
                    text = *LocString(0x4c4c80).GetText();
                    for (unsigned int i = 0; i < v288.size(); ++i)
                    {
                        text.append(L"\n");
                        text.append(*static_cast<ECBase::ECString *>(v288.At(i)));
                    }
                    popup.locs28[0].AssignText(*LocString(0x4f76b).GetText());
                    popup.slots[0].Assign(L"GUI.DialogBoxClosed");
                }
                else
                {
                    int btnIdx = 1;
                    if (v278.size() > 0)
                    {
                        text = *LocString(0x590bb).GetText();
                        for (unsigned int i = 0; i < v278.size(); ++i)
                        {
                            text.append(L"\n");
                            text.append(*static_cast<ECBase::ECString *>(v278.At(i)));
                        }
                    }
                    else
                    {
                        text = *LocString(0x590ba).GetText();
                        for (unsigned int i = 0; i < v258.size(); ++i)
                        {
                            text.append(L"\n");
                            text.append(*static_cast<ECBase::ECString *>(v258.At(i)));
                        }
                        ECBase::ECString cmd;
                        ECBase::ECString::Format(&cmd, L"CClientExoApp.GUIDialogResult 1 0");
                        popup.locs28[1].AssignText(*LocString(0x5debe).GetText());
                        popup.slots[1] = cmd;
                        btnIdx = 2;
                    }
                    popup.locs28[0].AssignText(*LocString(0x60afd).GetText());
                    popup.slots[0].Assign(L"CClientExoApp.GUIDialogResult 2 0");
                    popup.locs28[btnIdx].AssignText(*LocString(0x4f76c).GetText());
                    popup.slots[btnIdx].Assign(L"CClientExoApp.GUIDialogResult");
                }
                popup.first.AssignText(text);
                *(unsigned char *)&popup.showInputBox = 0;
                if (guiSystem != 0)
                {
                    static_cast<GUI::DragonAgeGUISystem *>(guiSystem)->ShowPopup(&popup);
                }
                delete file;
                return 0;
            }
        }
    }
    else
    {
        if (!field_0x299)
        {
            ECBase::ECString unauthList;
            AddInsManager *addIns = EclipseGame::Get()->GetAddInManager();
            for (unsigned int i = 0; i < addIns->GetCount(); ++i)
            {
                if (static_cast<AddInRecord *>(addIns->At(i))->w00.ToLowerAscii() == name.ToLowerAscii() &&
                    static_cast<AddInRecord *>(addIns->At(i))->b15e != 0 &&
                    static_cast<AddInRecord *>(addIns->At(i))->b15f == 0)
                {
                    unauthList.append(L"\n" + static_cast<AddInRecord *>(addIns->At(i))->w38);
                }
            }
            if (!unauthList.empty())
            {
                PopupData popup;
                ECBase::ECString msg(*LocString(0x6311e).GetText());
                msg.append(unauthList);
                popup.first.AssignText(msg);
                *(unsigned char *)&popup.showInputBox = 0;
                moduleName = name;
                popup.locs28[0].AssignText(*LocString(0x295cd).GetText());
                popup.slots[0].Assign(L"CClientExoApp.LoadModuleSkipUnauthorized");
                popup.locs28[1].AssignText(*LocString(0x4f76c).GetText());
                popup.slots[1].Assign(L"GUI.DialogBoxClosed");
                if (guiSystem != 0)
                {
                    static_cast<GUI::DragonAgeGUISystem *>(guiSystem)->ShowPopup(&popup);
                }
                delete file;
                return 0;
            }
        }
    }

    delete file;
    GameModeLoadingData *data = new GameModeLoadingData(((unsigned char)a8 != 0) ? 2 : 8, (unsigned char)a8, &name);
    SetGameMode(9, 1, data);
    if (addInWarningAccepted && EclipseGame::Get() != 0)
    {
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(0x47414d45, 0x50414946, &name, 0);
    }
    addInWarningAccepted = false;
    field_0x299 = false;
    GameMode::ResetTimeInModes();
    return 1;
}

static __forceinline void LoadSelectedSlot(ECBase::ECString &slot, unsigned first, unsigned last)
{
    g_clientExoApp->LoadGameFromSlot(&slot, first, last);
}

// From src/App/0x005DA500_CClientExoApp_LoadGameFromSlot.cpp
// FUNCTION: 0x005DA500
bool CClientExoApp::LoadGameFromSlot(ECBase::ECString *path, unsigned int a2, unsigned int a3)
{
    ECBase::ECString slot;
    SaveGame *pSave = new SaveGame();
    if (pSave->LoadFromSlot(path, a2, a3) == 1)
    {
        slot = pSave->GetCampaignResource();
    }
    if (slot.size() != 0)
    {
        SaveGame *oldSave = this->saveGame;
        this->saveGame = pSave;
        if (LoadModule(slot, 1) == 0)
        {
            if (this->saveGame)
            {
                delete this->saveGame;
            }
            this->saveGame = oldSave;
            this->str218.Assign(L"");
            this->str234 = *path;
            this->pendingLoadSlot = a2;
            this->pendingLoadSlotKind = a3;
            return false;
        }
        if (oldSave)
        {
            delete oldSave;
        }
    }
    else
    {
        if (pSave)
        {
            delete pSave;
        }
        PopupData popup;
        popup.first.SetStringId(0x5b697);
        *(unsigned char *)&popup.showInputBox = false;
        popup.locs28[0].SetStringId(0x4f76b);
        popup.slots[0].Assign(L"GUI.DialogBoxClosed");
        GUI::DragonAgeGUISystem *gs = (GUI::DragonAgeGUISystem *)g_clientExoApp->guiSystem;
        if (gs != 0)
        {
            gs->ShowPopup(&popup);
        }
    }
    if (this->saveGame == 0)
    {
        this->saveGame = new SaveGame();
    }
    this->str218.Assign(L"");
    this->str234.Assign(L"");
    this->pendingLoadSlot = 0;
    this->pendingLoadSlotKind = 0;
    return false;
}

// FUNCTION: 0x005DA7B0
bool CClientExoApp::LoadGameFromFile(ECBase::ECString *path)
{
    ECBase::ECString &(ECBase::ECString::*copyString)(const ECBase::ECString &) = &ECBase::ECString::operator=;
    ECBase::ECString *savedPath = path;
    ECBase::ECString localName;
    SaveGame *newSave = new SaveGame;
    if (newSave->Read(savedPath) == 1)
    {
        (localName.*copyString)(newSave->GetCampaignResource());
    }
    if (localName.size() != 0)
    {
        SaveGame *oldSave = saveGame;
        saveGame = newSave;
        if (LoadModule(localName, 1) == 0)
        {
            SaveGame *cur = saveGame;
            delete cur;
            saveGame = oldSave;
            (((ECBase::ECString *)&str218)->*copyString)(*savedPath);
            str234.Assign(L"");
            pendingLoadSlot = 0;
            pendingLoadSlotKind = 0;
            return false;
        }
        if (oldSave)
            delete oldSave;
    }
    else
    {
        if (newSave)
            delete newSave;
        PopupData popup;
        popup.first.SetStringId(0x5b697);
        *(unsigned char *)&popup.showInputBox = 0;
        popup.locs28[0].SetStringId(0x4f76b);
        ((ECBase::ECString *)&popup.slots[0])->Assign(L"GUI.DialogBoxClosed");
        GUI::DragonAgeGUISystem *gs = static_cast<GUI::DragonAgeGUISystem *>(g_clientExoApp->guiSystem);
        if (gs)
            gs->ShowPopup(&popup);
    }
    if (saveGame == 0)
        saveGame = new SaveGame;
    str218.Assign(L"");
    str234.Assign(L"");
    pendingLoadSlot = 0;
    pendingLoadSlotKind = 0;
    return false;
}

// FUNCTION: 0x005DAA30
bool CClientExoApp::HandleMessage_GUIDialogResultMessage(const GUIDialogResultMessage &message)
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::DialogBoxClosedMessage closed;
        Messages::Send(&closed, gui);
    }
    switch (message.result)
    {
    case 1:
        for (unsigned int i = 0; i < v268.size(); ++i)
            EclipseGame::Get()->GetAddInManager()->EnableAddIn(v268[i], true, false);
        EclipseGame::Get()->GetAddInManager()->MarkAddInsXmlDirty();
        EclipseGame::Get()->GetAddInManager()->ApplyChanges();
        if (str218.size() == 0)
            LoadSelectedSlot(str234, pendingLoadSlot, pendingLoadSlotKind);
        else
            g_clientExoApp->LoadGameFromFile(&str218);
        break;
    case 2: {
        ECBase::ECString title(LocString(0x62a52).GetText()->c_str());
        PopupData popup;
        popup.first.AssignText(title);
        *(unsigned char *)&popup.showInputBox = false;
        popup.locs28[0].AssignText(*LocString(0x60afd).GetText());
        popup.slots[0].Assign(L"CClientExoApp.GUIDialogResult 3 0");
        popup.locs28[1].AssignText(*LocString(0x4f76c).GetText());
        popup.slots[1].Assign(L"CClientExoApp.GUIDialogResult");
        if (guiSystem != 0)
            static_cast<GUI::DragonAgeGUISystem *>(guiSystem)->ShowPopup(&popup);
        break;
    }
    case 3:
        addInWarningAccepted = true;
        if (str218.size() == 0)
            LoadSelectedSlot(str234, pendingLoadSlot, pendingLoadSlotKind);
        else
            g_clientExoApp->LoadGameFromFile(&str218);
        break;
    }
    if (gui != 0 && GetGameMode() == 8)
    {
        GUI::GUIScene *scene = gui->Scene(0x12);
        if (scene->shown == 0)
            gui->ShowScene(0x12);
    }
    return true;
}

// From
// src/App/0x005DAD90_CClientExoApp_HandleMessage_LoadModuleSkipUnauthorizedMessage.cpp
// FUNCTION: 0x005DAD90
bool CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage(const ::LoadModuleSkipUnauthorizedMessage &message)
{
    IGUISystem *gui = g_clientExoApp->guiSystem;
    if (gui != 0)
    {
        GUI::DialogBoxClosedMessage msg;
        Messages::Send(&msg, gui);
    }
    if (moduleName.size() != 0)
    {
        field_0x299 = true;
        LoadModule(moduleName, 0);
    }
    return true;
}

// FUNCTION: 0x005DAE50 SmartData::ArrayFromText<?>

// From src/Resources/0x005DAEB0_RIMTreeManager_RIMTreeManager.cpp
// FUNCTION: 0x005DAEB0
RIMTreeManager::RIMTreeManager() : Messages::Observable(), rootTree(0), unloadTimer(0.0)
{
}

// FUNCTION: 0x005DAF60
CClientExoApp::CClientExoApp(const CClientExoApp &o)
    : SmartObject(o), moduleInfos(o.moduleInfos), attr74(o.attr74), reserved9C(o.reserved9C), reservedA0(o.reservedA0),
      str_a4(o.str_a4), moduleResourceManager(o.moduleResourceManager), clientAIMaster(o.clientAIMaster),
      netLayer(o.netLayer), objectArray(o.objectArray), player(o.player), worldTimer(o.worldTimer),
      pausedFlag(o.pausedFlag), secondPausedFlag(o.secondPausedFlag), pausedSince(o.pausedSince),
      pausedTotal(o.pausedTotal), worldClocksStopped(o.worldClocksStopped), projectileManager(o.projectileManager),
      moduleSubsystem(o.moduleSubsystem), world(o.world), graphicsDriver(o.graphicsDriver),
      gameModeController(o.gameModeController), pathfindingWorld(o.pathfindingWorld), keyboard(o.keyboard),
      saveGame(o.saveGame), saveLoadProxy(o.saveLoadProxy), screenFade(o.screenFade), guiSystem(o.guiSystem),
      reserved15C(o.reserved15C), reserved160(o.reserved160), reservedVec170(o.reservedVec170),
      reservedVec180(o.reservedVec180), reserved190(o.reserved190), reserved194(o.reserved194),
      reserved198(o.reserved198), reserved19C(o.reserved19C), reserved1A0(o.reserved1A0), reserved1A4(o.reserved1A4),
      reserved1A8(o.reserved1A8), aiMaster(o.aiMaster), groupHostility(o.groupHostility), reserved1B4(o.reserved1B4),
      reserved1B8(o.reserved1B8), reserved1BC(o.reserved1BC), reserved1C0(o.reserved1C0), reserved1C4(o.reserved1C4),
      reserved1C8(o.reserved1C8), reserved1CC(o.reserved1CC), reserved1D0(o.reserved1D0), reserved1D4(o.reserved1D4),
      reserved1D8(o.reserved1D8), clientVirtualMachineCommands(o.clientVirtualMachineCommands),
      nameRegistry(o.nameRegistry), scriptCommands(o.scriptCommands), netHostState(o.netHostState), v1ec(o.v1ec),
      reserved1FC(o.reserved1FC), reserved200(o.reserved200), playStartupMovies(o.playStartupMovies),
      reserved208(o.reserved208), reserved20C(o.reserved20C), conversationParameter(o.conversationParameter),
      conversationAmbient(o.conversationAmbient), str218(o.str218), str234(o.str234),
      pendingLoadSlot(o.pendingLoadSlot), pendingLoadSlotKind(o.pendingLoadSlotKind), v258(o.v258), v268(o.v268),
      v278(o.v278), v288(o.v288), addInWarningAccepted(o.addInWarningAccepted), field_0x299(o.field_0x299),
      moduleName(o.moduleName), moduleId(o.moduleId), timeScale(o.timeScale), timeScaleHolds(o.timeScaleHolds)
{
}

// FUNCTION: 0x005DB4C0 SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::SetFromText

// From
// src/App/0x005DB540_CClientExoApp_RegisterHandler_GUIDialogResultMessage.cpp
// FUNCTION: 0x005DB540
void CClientExoApp::RegisterHandler_GUIDialogResultMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler< ::CClientExoApp, GUIDialogResultMessage,
                                                             &::CClientExoApp::HandleMessage>
        H;
    H *h = (H *)::operator new(0x10);
    if (h != 0)
    {
        h = ConstructHandler(h, &CClientExoApp::HandleMessage_GUIDialogResultMessage);
    }
    else
    {
        h = 0;
    }
    if (!(GUIDialogResultMessage::GetType::s_guard & 1))
    {
        GUIDialogResultMessage::GetType::s_guard |= 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry *r = (MessageRegistry *)this;
    r->Register(CClientExoApp::StaticClassInfo(), &GUIDialogResultMessage::s_classInfo, h);
}

namespace ECFileAccess
{
bool __cdecl FindAllFiles(const ECBase::ECString *path, AppDirectoryList *files, bool sort);

} // namespace ECFileAccess
__forceinline ECFileAccess::DirectoryEntry::DirectoryEntry() : lastWriteTime(0), fileSize(0), isDirectory(false)
{
}

static __forceinline ECFileAccess::DirectoryEntry &CurrentDirEntry(AppDirectoryList &files,
                                                                   const AppDirectoryList::Cursor &cursor)
{
    return cursor.second ? *cursor.first : files.defaultValue;
}

static __forceinline AddInRecord &GetAddInRecord(std::vector<AddInRecord> &records, unsigned int index)
{
    return index < records.size() ? records[index] : ECBase::ECDynArray<AddInRecord>::s_default;
}

static __forceinline void AppendModule(ECBase::ECDynArray<ModuleInfo *> *modules, ModuleInfo *module)
{
    modules->push_back(module);
}

// From
// src/App/0x005DB5A0_CClientExoApp_RegisterHandler_LoadModuleSkipUnauthorizedMessage.cpp
// FUNCTION: 0x005DB5A0
void CClientExoApp::RegisterHandler_LoadModuleSkipUnauthorizedMessage()
{
    SkipUnauthorizedHandler *h = (SkipUnauthorizedHandler *)::operator new(0x10);
    if (h != 0)
    {
        h = ConstructSkipUnauthorizedHandler(h, &CClientExoApp::HandleMessage_LoadModuleSkipUnauthorizedMessage);
    }
    else
    {
        h = 0;
    }
    if ((LoadModuleSkipUnauthorizedMessage::GetType::s_guard & 1) == 0)
    {
        LoadModuleSkipUnauthorizedMessage::GetType::s_guard |= 1;
        LoadModuleSkipUnauthorizedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry *reg = (MessageRegistry *)this;
    reg->Register(StaticClassInfo(), &LoadModuleSkipUnauthorizedMessage::s_classInfo, h);
}

// FUNCTION: 0x005DB6E0
ModuleResourceManager::ModuleResourceManager() : packageNames(0)
{
    currentTree = 0;
    resourcesLoaded = false;
    rulesLoaded = false;
}

// FUNCTION: 0x005DB760 ModuleResourceManager::~ModuleResourceManager

// FUNCTION: 0x005DB7F0
bool CClientExoApp::Initialize()
{
    worldTimer = new EC::WorldTimer;
    objectArray = new CGameObjectArray;
    netLayer = static_cast<CNetLayer *>(CNetLayer::CreateInstance());
    netLayer->Initialize(g_clientExoApp);
    world = new World;
    LogInitializeStep(0x256, L"Initialize - Per Frame AI");
    clientAIMaster = new ClientAIMaster;
    if (!player)
    {
        player = new CCPlayer(0);
        SmartData::TokenManager::Get()->RegisterToken(L"Player", player);
    }
    RegisterTokenRoot(L"Objects", &s_objectsRoot);
    g_VirtualMachine = new CVirtualMachine(Extension(L".ncc"), Extension(L".nsc"), Extension(L".ndc"));
    clientVirtualMachineCommands = new CClientVirtualMachineCommands;
    g_VirtualMachine->SetCommandImplementer(clientVirtualMachineCommands);
    CTlkTable::CreateGlobal(this);
    unsigned int seed = (unsigned int)_time64(0);
    srand(seed);
    g_randomSeed = seed;
    if (!g_rules)
    {
        LogInitializeStep(0x277, L"Initialize - Game Rules");
        ProfileLoadTag(5);
        g_rules = new CRules;
        g_rules->Reload();
        ProfileLoadTag(5);
    }
    if (g_rules)
    {
        LogInitializeStep(0x281, L"Initialize - Main AI");
        aiMaster = new AIMaster;
    }
    if (EclipseGame::Get())
        reinterpret_cast<AddInsManager *>(EclipseGame::Get())->LoadAddInsXml(false);
    ProfileLoadTag(8);
    LogInitializeStep(0x2a1, L"Initialize - Scripting Engine");
    g_pVirtualMachine = new CVirtualMachine(Extension(L".ncs"), Extension(L".nss"), Extension(L".ndb"));
    scriptCommands = new CVirtualMachineCommands;
    g_pVirtualMachine->SetCommandImplementer(scriptCommands);
    ProfileLoadTag(8);
    if (!moduleResourceManager)
    {
        LogInitializeStep(0x2aa, L"Initialize - Module RIM Manager");
        moduleResourceManager = new ModuleResourceManager;
        g_tlkTable->Observe(moduleResourceManager);
    }
    LogInitializeStep(0x2b0, L"Initialize - Pathfinding");
    pathfindingWorld = Pathfinding::World::CreateInstance();
    if (!saveLoadProxy)
    {
        saveLoadProxy = new SaveLoadProxy;
        SmartData::TokenManager::Get()->RegisterToken(L"SaveLoad", saveLoadProxy);
    }
    screenFade = new ScreenFade;
    screenFade->CreateEffects();
    if (!gameModeController)
    {
        LogInitializeStep(0x2bf, L"Initialize - Game Mode Controller");
        gameModeController = new GameModeController;
        if (gameModeController)
            gameModeController->Initialize(0);
    }
    Animation::InitializeLookAtThresholds();
    SmartData::TokenManager::Get()->RegisterToken(L"Client", this);
    ECBase::ECString::Format(attr74.GetValueAddress(), L"v%d",
                             reinterpret_cast<BuildVersion *>(EngineServices::GetBuildVersion())->GetBuildNumber());
    attr74.NotifyObservers();
    timeScale.from = 1.0f;
    timeScale.active = false;
    timeScale.to = 1.0f;
    timeScale.duration = 0.0f;
    timeScale.elapsed = 0.0f;
    timeScale.current = 1.0f;
    g_clientExoApp->guiSystem->ShowScene(0x2d);
    g_clientExoApp->guiSystem->ShowScene(0x1e);
    keyboard.Initialize();
    return true;
}

// From src/App/0x005DC190_CClientExoApp_Clone.cpp
// FUNCTION: 0x005DC190
SmartData::SmartObject *CClientExoApp::Clone()
{
    return new CClientExoApp(*this);
}

// FUNCTION: 0x005DC200 MessageFactoryRegistry::RegisterText<GUIDialogResultMessage>

// FUNCTION: 0x005DC2C0 MessageFactoryRegistry::RegisterText<LoadModuleSkipUnauthorizedMessage>

// From src/App/0x005DC380_CClientExoApp_RegisterMessageHandlers.cpp
// FUNCTION: 0x005DC380
void CClientExoApp::RegisterMessageHandlers()
{
    CClientExoApp *self = (CClientExoApp *)MessageRegistry::Get();
    self->RegisterHandler_GUIDialogResultMessage();
    self = (CClientExoApp *)MessageRegistry::Get();
    self->RegisterHandler_LoadModuleSkipUnauthorizedMessage();
}

// FUNCTION: 0x005DC3A0
void CClientExoApp::RegisterClass()
{
    Messages::ClassInfo *p = StaticClassInfo();
    if (p->id == -1)
    {
        static_cast<SmartData::SmartObject *>(this)->SmartData::SmartObject::RegisterClass();
        CClientExoApp::RegisterMessageHandlers();
    }
}

// From src/App/0x005DC510_CClientExoApp_CClientExoApp.cpp
// FUNCTION: 0x005DC510
CClientExoApp::CClientExoApp()
    : moduleInfos(ECBase::ECDynArray<ModuleInfo *>(0)), attr74(ECBase::ECString()), reserved9C(0), reservedA0(0),
      str_a4(), moduleResourceManager(0), clientAIMaster(0), netLayer(0), objectArray(0), player(0), worldTimer(0),
      pausedFlag(false), secondPausedFlag(false), pausedSince(0), pausedTotal(0), worldClocksStopped(0),
      projectileManager(0), moduleSubsystem(0), world(0), graphicsDriver(0), gameModeController(0), pathfindingWorld(0),
      keyboard(), saveGame(0), saveLoadProxy(0), screenFade(0), guiSystem(0), reserved15C(1), reserved160(0),
      reservedVec170(0.0f, 0.0f, 0.0f), reservedVec180(0.0f, 0.0f, 0.0f), reserved190(0), reserved194(0),
      reserved198(0), reserved19C(0), reserved1A0(0), reserved1A4(0), reserved1A8(0), aiMaster(0), groupHostility(0),
      reserved1B4(0), reserved1B8(0), reserved1BC(0), reserved1C0(0), reserved1C4(0), clientVirtualMachineCommands(0),
      nameRegistry(0), scriptCommands(0), netHostState(0), v1ec(0), reserved1FC(0), reserved200(0),
      playStartupMovies(1), reserved208(0), reserved20C(DAT_00B5940C), conversationParameter(0), conversationAmbient(0),
      str218(), str234(), v258(0), v268(0), v278(0), v288(0), addInWarningAccepted(false), field_0x299(false),
      moduleName(), moduleId(-1), timeScaleHolds(0)
{
    SmartData::TokenManager::Get()->RegisterToken(L"CClientExoApp", this);
    if (StaticClassInfo()->id == -1)
    {
        SmartData::SmartObject::RegisterClass();
        CClientExoApp::RegisterMessageHandlers();
    }
    AddNamedMember(L"ModuleInfoList", &moduleInfos);
    AddNamedMember(L"VersionString", &attr74);
    AddNamedMember(L"Paused", &pausedFlag);
    AddNamedMember(L"UserPaused", &secondPausedFlag);
    MessageFactoryRegistry::Get()->RegisterText<GUIDialogResultMessage>(L"GUIDialogResultMessage");
    MessageFactoryRegistry::Get()->RegisterText<LoadModuleSkipUnauthorizedMessage>(
        L"LoadModuleSkipUnauthorizedMessage");
}

// From src/App/0x005DCC20_CClientExoApp_CreateInstance.cpp
// FUNCTION: 0x005DCC20
void *CClientExoApp::CreateInstance()
{
    if (g_clientExoApp == 0)
    {
        g_clientExoApp = new CClientExoApp();
    }
    return g_clientExoApp;
}

// FUNCTION: 0x005DCCA0 ECBase::ECDynArray<AddInRecord>::ECDynArray

// FUNCTION: 0x005DCD00
void CClientExoApp::RefreshModuleInfoList(void *moduleInfoList)
{
    ECBase::ECDynArray<ModuleInfo *> *modules = static_cast<ECBase::ECDynArray<ModuleInfo *> *>(moduleInfoList);
    modules->DeleteAll(false);
    ECBase::ECString path = ECFileAccess::Aliases::Get()->Path(L"MODULES:");
    AppDirectoryList files((ECFileAccess::DirectoryEntry()));
    if (ECFileAccess::FindAllFiles(&path, &files, false))
    {
        AppDirectoryList::Cursor cursor;
        files.front(&cursor);
        while (cursor.second)
        {
            if (!CurrentDirEntry(files, cursor).name.EqualsNoCase(L"single player"))
            {
                ModuleInfo *module = LoadModuleInfoFromCif(path, CurrentDirEntry(files, cursor).name);
                if (module)
                    modules->push_back(module);
            }
            files.GetNext(&cursor);
        }
    }

    path = ECFileAccess::Aliases::Get()->Path(L"WRITE_MODULES:");
    if (ECFileAccess::FindAllFiles(&path, &files, false))
    {
        AppDirectoryList::Cursor cursor;
        files.front(&cursor);
        while (cursor.second)
        {
            if (!cursor.second)
                return;
            {
                ECBase::ECString name = cursor.first->name;
                if (!name.EqualsNoCase(L"single player"))
                {
                    bool found = false;
                    const unsigned count = modules->size();
                    for (unsigned i = 0; i < count; ++i)
                    {
                        if ((*modules)[i]->name.GetValueAddress()->EqualsNoCase(name))
                        {
                            found = true;
                            break;
                        }
                    }
                    if (!found)
                    {
                        ModuleInfo *module = LoadModuleInfoFromCif(path, name);
                        if (module)
                            modules->push_back(module);
                    }
                }
                files.GetNext(&cursor);
            }
        }
    }

    ECBase::ECDynArray<AddInRecord> records(*EclipseGame::Get()->GetAddInManager());
    const int count = records.size();
    for (int i = 0; i < count; ++i)
    {
        if (GetAddInRecord(records, i).enabled && GetAddInRecord(records, i).addInType == 2 &&
            (GetAddInRecord(records, i).b15f || !GetAddInRecord(records, i).b15e))
        {
            AppendModule(modules, new ModuleInfo(GetAddInRecord(records, i).w1c, GetAddInRecord(records, i).w38, L""));
        }
    }
}

extern const unsigned char DAT_00B588D6;

// FUNCTION: 0x00AD01C0 `dynamic initializer for 'DAT_00c327f0''
int DAT_00c327f0 = DAT_00B588D6;

// FUNCTION: 0x00AD01D0 `dynamic initializer for 'CClientExoApp::s_objectsRoot''
// FUNCTION: 0x00AD63F0 `dynamic atexit destructor for 'CClientExoApp::s_objectsRoot''
SmartData::Attribute<unsigned int, ExplicitObjectIDMemberLookup> CClientExoApp::s_objectsRoot;

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x005DD310
void CClientExoApp::ReturnToStartMenu(int showCredits)
{
    SetPaused(0, 0);
    if (EclipseGame::Get()->f1E8 != 0)
    {
        ECBase::ECDynArray<ModuleInfo *> *arr = moduleInfos.GetValueAddress();
        arr->DeleteAll(false);
        RefreshModuleInfoList(arr);
        moduleInfos.NotifyObservers();
    }
    bool ok = false;
    unsigned n104 = *reinterpret_cast<unsigned *>(reinterpret_cast<char *>(EclipseGame::Get()) + 0x104);
    if (n104 > 0)
    {
        EclipseGame *g = EclipseGame::Get();
        GameModeLoadingState *ld = static_cast<GameModeLoadingState *>(GetLoadingData());
        ld->moduleName = g->strF0;
        ok = LoadModule(EclipseGame::Get()->strF0, 0) == 1;
        StrF0(EclipseGame::Get()) = g_emptyString;
    }
    if (!ok)
    {
        if (showCredits != 0)
        {
            ECBase::ECString a = GameModePregame::MakeCreditsFileName(L"dao");
            CCModule *m = GetModule();
            if (m != 0)
            {
                ECBase::ECString b = GameModePregame::MakeCreditsFileName(m->ForScript_GetName());
                if (ECResMan::Manager()->HasResource(b))
                {
                    a = b;
                }
            }
            GUI::GUIScene *r = guiSystem->Scene(0x3e);
            if (r != 0)
            {
                static_cast<GUI::GUICredits *>(r)->credits = a;
            }
        }
        GameModePregameData *p = static_cast<GameModePregameData *>(::operator new(sizeof(GameModePregameData)));
        if (p != 0)
        {
            int credits = showCredits ? 62 : -1;
            new (p) GameModePregameData;
            p->initialSceneId = credits;
            p->popup = 0;
        }
        else
        {
            p = 0;
        }
        gameModeController->SetGameMode(8, 0, p);
    }
    if (EclipseGame::Get() != 0 && g_ClientOptions != 0)
    {
        if (g_ClientOptions->attr250.Get())
        {
            EclipseGame *e = EclipseGame::Get();
            DADM *f = &e->GetOnlineFeatures()->dadm;
            if (f != 0 && f->offerResetRequested == 0)
            {
                f->RequestOfferReset();
                f->offerResetRequested = 1;
            }
        }
    }
}

// FUNCTION: 0x005DD5A0
void CClientExoApp::PlayStartupMoviesOrReturnToStartMenu()
{
    GameModeMovie *movie = static_cast<GameModeMovie *>(gameModeController->modes[10]);
    char b = static_cast<EngineServices *>(EngineServices::Get())->GetByte_0xE4();
    if (b != 1 && movie != 0)
    {
        EclipseGame *g = EclipseGame::Get();
        if (!(g->str144.size() > 0) && playStartupMovies != 0)
        {
            if (movie->PlayStartupMovies() != 0)
                return;
        }
    }
    ReturnToStartMenu(0);
}

namespace SmartData
{
template <> bool PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ModuleInfo *> >::IsValid()
{
    return index >= 0 && index < (int)view->size();
}

} // namespace SmartData

static inline void SetPlatformWindowTitle(Eclipse::IPlatform *platform, const wchar_t *title)
{
    SetWindowTextW((HWND)platform->vf10(), title);
}

static inline CCArea *GetAreaForControlledCreature(CClientExoApp *app)
{
    return (CCArea *)(app->GetAreaById(app->GetControlledCreatureAreaId()));
}

static inline CCObject *LookupAppObject(unsigned int id)
{
    return g_clientExoApp->GetObjectById(id);
}

static inline Messages::ClassInfo *GetAppStaticClassInfo()
{
    return CClientExoApp::StaticClassInfo();
}
