#define wstring ObserverSDKWString
#include <vector>
#undef wstring
// Candidate for 0x005D7180 CClientExoApp::ShutdownGame.
#include <StdWString.h>
// Keep the independent helper layouts in these legacy headers distinct.
#define ECDynArray ObserverDynArray
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef ECDynArray
#include "CRules.h"  // verified class header (tools/adopt.py)
#define wstring CommandWString
#include "CClientVirtualMachineCommands.h"  // verified class header (tools/adopt.py)
#undef wstring
#define Observer TlkObserver
#define Stub TlkStub
namespace TalkTableContainers {
using std::_Vector_iterator;
using std::allocator;
using std::_Container_base;
using ECBase::ECString;
}
#define std TalkTableContainers
#include "CTlkTable.h"  // verified class header (tools/adopt.py)
#undef std
#undef Stub
#undef Observer
#include "NameRegistry.h"  // verified class header (tools/adopt.py)
#include "Pathfinding/World.h"  // verified class header (tools/adopt.py)

class IGUISystem {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void SetFlag(int id);   // slot 0x38/4 = 14
};

class Disposable {
public:
    virtual ~Disposable();
};

class ModuleResourceManager {
public:
    virtual ~ModuleResourceManager();
    void UnloadModuleResources();
};


namespace Messages {

}

namespace SmartData {
class Holder {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int Hash(ECBase::ECString* name);  // slot 0x18/4 = 6
};
class TokenManager {
public:
    int unk0;
    Holder inner4;
    static TokenManager* Get();
    void RemoveRoot(unsigned int key);
    void ClearObject(unsigned int key);
};
}

class GameModeController {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~GameModeController();
    void Shutdown();
    void DestroyModes();
};

class ClientAIMaster { public: ~ClientAIMaster(); };
class AIMaster { public: ~AIMaster(); };
class GroupHostility { public: ~GroupHostility(); };
class CVirtualMachine { public: ~CVirtualMachine(); static __forceinline void operator delete(void* p) { ::operator delete(p); } };
class Stub { public: void NoOp(); };
class ScreenFade { public: void Release(); };


class CCPlayer { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual ~CCPlayer(); };

class CNetLayer {
public:
    virtual ~CNetLayer();
    virtual void v1();
    virtual void v2();
    virtual int Shutdown();
    virtual void v4();
    virtual int CloseUdpSockets(int kind);
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual int EndSession();
};
class SaveLoadProxy { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual ~SaveLoadProxy(); };
class ScriptCommands { public: virtual ~ScriptCommands(); };
class WorldTimer { public: virtual ~WorldTimer(); };


class CTlkTable2;
extern CTlkTable* g_tlkTable;
extern CRules* g_rules;
extern CVirtualMachine* g_pVirtualMachine;
extern int DAT_00c4be88;


class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    void UnloadModule();
    void ShutdownGame();

    char pad0[0xbc];
    ModuleResourceManager* moduleResourceManager;  // c0
    ClientAIMaster* clientAIMaster;                // c4
    CNetLayer* netLayer;                           // c8
    Stub* stubObject;                              // cc
    CCPlayer* player;                              // d0
    WorldTimer* worldTimer;                        // d4
    char pad1[0x10c - 0xd8];
    Stub* field10C;                                // 10c
    char pad2[0x114 - 0x110];
    GameModeController* gameModeController;        // 114
    Pathfinding::World* pathfindingWorld;          // 118
    char pad3[0x150 - 0x11c];
    SaveLoadProxy* saveLoadProxy;                  // 150
    ScreenFade* screenFade;                        // 154
    IGUISystem* guiSystem;                         // 158
    char pad4[0x1ac - 0x15c];
    AIMaster* aiMaster;                            // 1ac
    GroupHostility* groupHostility;                // 1b0
    char pad5[0x1dc - 0x1b4];
    CClientVirtualMachineCommands* clientVirtualMachineCommands;  // 1dc
    NameRegistry* field1E0;                        // 1e0
    ScriptCommands* scriptCommands;                // 1e4
};

extern CClientExoApp* g_clientExoApp;

// The file and token names are the caller's temporaries, converted from the literals at the call (no /GS buffer cookie, as the
// original): inline helpers taking const ECString&.
__forceinline void RemoveTokenRoot(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->RemoveRoot(tm->inner4.Hash((ECBase::ECString*)&name));
}
__forceinline void ClearTokenObject(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->inner4.Hash((ECBase::ECString*)&name));
}

__forceinline void UnloadTlkFile(const ECBase::ECString& name)
{
    g_tlkTable->UnloadFile(name);
}

// FUNCTION: 0x005D7180
void CClientExoApp::ShutdownGame()
{
    if (g_clientExoApp != 0) {
        IGUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->SetFlag(0x2d);
            gui->SetFlag(0x1e);
        }
    }
    if (g_tlkTable != 0) {
        ((Messages::Observer*)((char*)g_tlkTable + 8))->StopObserving(moduleResourceManager);
        UnloadTlkFile(L"Core");
    }
    if (gameModeController != 0) {
        gameModeController->Shutdown();
    }
    UnloadModule();
    RemoveTokenRoot(L"Objects");
    ClearTokenObject(L"Player");
    if (player != 0) {
        delete player;
        player = 0;
    }
    if (g_rules != 0) {
        delete g_rules;
        g_rules = 0;
    }
    if (stubObject != 0) {
        Stub* s = stubObject;
        s->NoOp();
        ::operator delete(s);
        stubObject = 0;
    }
    if (clientVirtualMachineCommands != 0) {
        delete clientVirtualMachineCommands;
        clientVirtualMachineCommands = 0;
    }
    if (g_pVirtualMachine != 0) {
        delete g_pVirtualMachine;
        g_pVirtualMachine = 0;
    }
    if (scriptCommands != 0) {
        delete scriptCommands;
        scriptCommands = 0;
    }
    if (netLayer != 0) {
        netLayer->EndSession();
        netLayer->CloseUdpSockets(DAT_00c4be88);
        netLayer->Shutdown();
        if (netLayer != 0) {
            delete netLayer;
        }
        netLayer = 0;
    }
    if (field10C != 0) {
        Stub* s = field10C;
        s->NoOp();
        ::operator delete(s);
        field10C = 0;
    }
    Pathfinding::World::DestroyInstance();
    pathfindingWorld = 0;
    if (moduleResourceManager != 0) {
        moduleResourceManager->UnloadModuleResources();
        if (moduleResourceManager != 0) {
            delete moduleResourceManager;
        }
        moduleResourceManager = 0;
    }
    if (gameModeController != 0) {
        gameModeController->DestroyModes();
        if (gameModeController != 0) {
            delete gameModeController;
        }
        gameModeController = 0;
    }
    if (field1E0 != 0) {
        NameRegistry* n = field1E0;
        n->~NameRegistry();
        ::operator delete(n);
        field1E0 = 0;
    }
    if (clientAIMaster != 0) {
        ClientAIMaster* c = clientAIMaster;
        c->~ClientAIMaster();
        ::operator delete(c);
        clientAIMaster = 0;
    }
    if (aiMaster != 0) {
        AIMaster* a = aiMaster;
        a->~AIMaster();
        ::operator delete(a);
        aiMaster = 0;
    }
    if (groupHostility != 0) {
        GroupHostility* g = groupHostility;
        g->~GroupHostility();
        ::operator delete(g);
        groupHostility = 0;
    }
    if (saveLoadProxy != 0) {
        ClearTokenObject(L"SaveLoad");
        if (saveLoadProxy != 0) {
            delete saveLoadProxy;
        }
        saveLoadProxy = 0;
    }
    if (screenFade != 0) {
        screenFade->Release();
        if (screenFade != 0) {
            Stub* s = (Stub*)screenFade;
            s->NoOp();
            ::operator delete(s);
        }
        screenFade = 0;
    }
    if (worldTimer != 0) {
        delete worldTimer;
        worldTimer = 0;
    }
}
