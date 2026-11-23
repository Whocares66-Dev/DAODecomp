#include <new>
#include <time.h>
#include <stdlib.h>
#define wstring ECWideString
#include "ECBase/ECString.h"
#include <hash_map>
#undef wstring
#include <StdWString.h>
#include "CRules.h"
#include "CKeyboardLCD.h"
#define vector TimerVector
#define ITimer WorldTimerBase
#include "EC/WorldTimer.h"
#undef ITimer
#undef vector
#define Stub AttributeStub
#include "SmartData/IAttribute.h"
#undef Stub
#define CVirtualMachineCmdImplementer AlternateCommandBase
#include "CVirtualMachineCmdImplementer.h"
#undef CVirtualMachineCmdImplementer
#define wstring ClientCommandString
#include "CClientVirtualMachineCommands.h"
#undef wstring
#include "Messages/Observer.h"
#define ECString TlkECString
#define ECDynArray TlkDynArray
#define Observer TlkObserver
#define Stub TlkStub
namespace TalkTableContainers {
using std::_Vector_iterator;
using std::allocator;
using std::_Container_base;
using std::wstring;
}
#define std TalkTableContainers
#include "CTlkTable.h"
#undef std
#undef Stub
#undef Observer
#undef ECDynArray
#undef ECString
#include "Pathfinding/World.h"
// Stand-ins below declare only the layout and operations used by Initialize.
namespace SmartData {
    class SmartObject {
        public:
        int pad0[0x58/4];
    };
    class TokenManager {
        public:
        static TokenManager* Get();
        void SetObject(unsigned, SmartObject*);
        void SetRoot(unsigned, void*);
        int unk0;
        char inner4[4];
    };
}
unsigned Crc32Wide(void*,int);
namespace SmartData {
    __forceinline void RegisterObject(const std::wstring& name,SmartObject* object) {
        TokenManager* manager = TokenManager::Get();
        unsigned key = Crc32Wide(name.cap >= 8 ? *(void**)name.buf : (void*)name.buf,name.size);
        manager->SetObject(key,object);
        ((IAttribute*)manager->inner4)->SetMemberName((void*)&name,key);
    }
}
class CVirtualMachineCommands : public CVirtualMachineCmdImplementer {
public:
    virtual ~CVirtualMachineCommands() throw();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int,int);
    virtual void ReportMessage(void*);
    virtual void ReportError(void*,int);
    virtual void* CreateGameDefinedStructure(int);
    virtual void DestroyGameDefinedStructure(int,void*);
    virtual int CompareGameDefinedStructure(int,void*,void*);
    virtual void* CopyGameDefinedStructure(int,void*);
    virtual int SaveGameDefinedStructure(int,void*,void*,void*);
    virtual int LoadGameDefinedStructure(int,void**,void*,int);
    virtual std::ClientCommandString GetGameDefinedStructureName(int);
    virtual std::ClientCommandString GetGameDefinedStructureDisplayName(int);
    virtual int DescribeGameDefinedStructure(int,int,int*,int,int);
    virtual void DescribeObject(unsigned,int*,void**,void**);
    virtual int ConnectDebugger();
    virtual void DisconnectDebugger();
    virtual int SendToDebugger(void*,int);
    virtual int ReceiveFromDebugger(void*,void*);
    virtual void vf64();
    int pad;
};
class CVirtualMachine {
    public:
    char pad[0x198c];
    CVirtualMachine(const std::wstring&,const std::wstring&,const std::wstring&);
    void SetCommandImplementer(CVirtualMachineCmdImplementer*);
};
extern CVirtualMachine *g_VirtualMachine, *g_pVirtualMachine;
extern CRules* g_rules;
extern unsigned g_randomSeed;
class AIMaster {
    public:
    char pad[0xa0];
    AIMaster();
};
class AddInsManager {
    public:
    void LoadAddInsXml(bool);
};
class EclipseGame {
    public:
    static AddInsManager* Get();
};
class ModuleResourceManager {
    public:
    char pad[0x94];
    ModuleResourceManager();
};
extern CTlkTable* g_tlkTable;
class SaveLoadProxy : public SmartData::SmartObject {
    public:
    char pad58[0x184-0x58];
    SaveLoadProxy();
};
class ScreenFade {
    public:
    char pad[0x20];
    ScreenFade();
    void CreateEffects();
};
class GameModeController {
    public:
    char pad[0xd8];
    GameModeController();
    int Initialize(int);
};
namespace Animation {
    void InitializeLookAtThresholds();
}
class CClientExoApp;
class CGameObjectArray {
    public:
    CGameObjectArray();
};
class Stub {
    public:
    Stub();
    static bool ReturnFalse();
    static void NoOp(int);
    int GetDword_0x0();
    void* GetAddress_0xC();
};
class CNetLayer {
    public:
    virtual void vf0();
    virtual void Initialize(CClientExoApp*);
    static CNetLayer* CreateInstance();
};
class ClientAIMaster {
    public:
    char pad[0x60];
    ClientAIMaster();
};
class CCPlayer : public SmartData::SmartObject {
    public:
    char pad58[0x8c-0x58];
    CCPlayer(void*);
};
class EngineServices {
    public:
    static Stub* GetBuildVersion();
    static int Get();
    static void* GetLog();
};
class ECLog {
    public:
    static void Log(void*,const wchar_t*,int,unsigned short,const wchar_t*,...);
};
extern CClientExoApp* g_clientExoApp;
namespace SmartData {
    class NoMemberLookup;
    class InternalStorage;
    class ObserverNotification;
    template<class T,class L,class S,class N> class Attribute {
        public:
        virtual void vf0();
        virtual void vf4();
        virtual void vf8();
        virtual void vfC();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void NotifyObservers();
        void* GetAddress_0xC();
        int unk4,unk8;
        T value;
    };
}
namespace GUI {
    class DragonAgeGUISystem {
        public:
        virtual void vf0();
        virtual void vf4();
        virtual void vf8();
        virtual void vfC();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
        virtual void vf30();
        virtual bool vf34(int);
    };
}
class GraphicsDriver;
class SaveGame;
class NameRegistry;
class CClientExoApp : public SmartData::SmartObject {
    public:
    char pad58[0x74-0x58];
    SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr74;
    char pad9C[0xc0-0x9c];
    ModuleResourceManager* moduleResourceManager;
    ClientAIMaster* clientAIMaster;
    CNetLayer* netLayer;
    CGameObjectArray* stubObject;
    CCPlayer* player;
    EC::WorldTimer* worldTimer;
    char padD8[0x10c-0xd8];
    Stub* field10C;
    GraphicsDriver* unk110;
    GameModeController* gameModeController;
    Pathfinding::World* pathfindingWorld;
    CKeyboardLCD keyboard;
    SaveGame* saveGame;
    SaveLoadProxy* saveLoadProxy;
    ScreenFade* screenFade;
    GUI::DragonAgeGUISystem* guiSystem;
    char pad15C[0x1ac-0x15c];
    AIMaster* aiMaster;
    char pad1b0[0x1dc-0x1b0];
    CClientVirtualMachineCommands* clientVirtualMachineCommands;
    NameRegistry* field1E0;
    CVirtualMachineCommands* scriptCommands;
    char pad1e8[0x2bc-0x1e8];
    float start, target, duration, current, unk2cc, elapsed;
    char pad2d4[4];
    bool active;
    static int s_objectsRoot;
    bool Initialize();
};
// FUNCTION: 0x005DB7F0
bool CClientExoApp::Initialize() {
    worldTimer = new EC::WorldTimer;
    stubObject = new CGameObjectArray;
    netLayer = CNetLayer::CreateInstance();
    netLayer->Initialize(g_clientExoApp);
    field10C = new Stub;
    if (!Stub::ReturnFalse() && EngineServices::Get())
    ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp", 0x256, 0x16, L"Initialize - Per Frame AI");
    clientAIMaster = new ClientAIMaster;
    if (!player) {
        player = new CCPlayer(0);
        std::wstring name(L"Player");
        SmartData::RegisterObject(name,player);
    }
    {
        std::wstring name(L"Objects");
        SmartData::TokenManager* m = SmartData::TokenManager::Get();
        unsigned h = Crc32Wide((void*)name.c_str(), name.size);
        m->SetRoot(h,&s_objectsRoot);
        ((SmartData::IAttribute*)m->inner4)->SetMemberName(&name,h);
    }
    g_VirtualMachine = new CVirtualMachine(L".ncc",L".nsc",L".ndc");
    clientVirtualMachineCommands = new CClientVirtualMachineCommands;
    g_VirtualMachine->SetCommandImplementer((CVirtualMachineCmdImplementer*)clientVirtualMachineCommands);
    ((void (__fastcall*)(CClientExoApp*))&CTlkTable::CreateGlobal)(this);
    unsigned seed = (unsigned)_time64(0);
    srand(seed);
    g_randomSeed = seed;
    if (!g_rules) {
        if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x277,0x16,L"Initialize - Game Rules");
        Stub::NoOp(5);
        g_rules = new CRules;
        g_rules->Load();
        Stub::NoOp(5);
    }
    if (g_rules) {
        if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x281,0x16,L"Initialize - Main AI");
        aiMaster = new AIMaster;
    }
    if (EclipseGame::Get()) EclipseGame::Get()->LoadAddInsXml(false);
    Stub::NoOp(8);
    if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x2a1,0x16,L"Initialize - Scripting Engine");
    g_pVirtualMachine = new CVirtualMachine(L".ncs",L".nss",L".ndb");
    scriptCommands = new CVirtualMachineCommands;
    g_pVirtualMachine->SetCommandImplementer(scriptCommands);
    Stub::NoOp(8);
    if (!moduleResourceManager) {
        if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x2aa,0x16,L"Initialize - Module RIM Manager");
        moduleResourceManager = new ModuleResourceManager;
        ((Messages::Observer*)((char*)g_tlkTable + 8))->Observe(moduleResourceManager);
    }
    if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x2b0,0x16,L"Initialize - Pathfinding");
    pathfindingWorld = Pathfinding::World::CreateInstance();
    if (!saveLoadProxy) {
        saveLoadProxy = new SaveLoadProxy;
        std::wstring name(L"SaveLoad");
        SmartData::RegisterObject(name,saveLoadProxy);
    }
    screenFade = new ScreenFade;
    screenFade->CreateEffects();
    if (!gameModeController) {
        if (!Stub::ReturnFalse() && EngineServices::Get()) ECLog::Log(EngineServices::GetLog(), L".\\cexoapp.cpp",0x2bf,0x16,L"Initialize - Game Mode Controller");
        gameModeController = new GameModeController;
        if (gameModeController) gameModeController->Initialize(0);
    }
    Animation::InitializeLookAtThresholds();
    {
        std::wstring name(L"Client");
        SmartData::RegisterObject(name,this);
    }
    ECBase::ECString::Format(attr74.GetAddress_0xC(),(unsigned short*)L"v%d",EngineServices::GetBuildVersion()->GetDword_0x0());
    attr74.NotifyObservers();
    start = 1.0f;
    active = false;
    target = 1.0f;
    duration = 0.0f;
    elapsed = 0.0f;
    current = 1.0f;
    g_clientExoApp->guiSystem->vf34(0x2d);
    g_clientExoApp->guiSystem->vf34(0x1e);
    keyboard.Initialize();
    return true;
}
