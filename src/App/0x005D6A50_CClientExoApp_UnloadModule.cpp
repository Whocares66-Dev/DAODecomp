// Candidate for 0x005D6A50 CClientExoApp::UnloadModule.

#include "RIMTreeManager.h"  // verified class header (tools/adopt.py)
namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
};
}

class CCModule {
public:
    virtual void vfunc0(int flags);
};

class AIMaster {
public:
    void ClearEvents();
};



class GroupHostility {
public:
    ~GroupHostility();
};

class SaveGame {
public:
    ~SaveGame();
};

class AbilityChains {
public:
    static void Clear();
};

class GameMode {
public:
    static void SendTimeInModesTelemetry();
};

namespace Animation {
class AnimationManager {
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
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void FlushCache();
    static AnimationManager* Get();
};
}

void __cdecl operator_delete(void* p);

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    CCModule* GetModule();
    void UnloadModuleResources();
    void* GetLoadingData();

    void UnloadModule();

    char pad0[0xbc];
    RIMTreeManager* moduleResourceManager;
    char pad1[0xcc - 0xc4];
    void* stubObject;
    char pad2[0x14c - 0xd0];
    SaveGame* saveGame;
    char pad3[0x158 - 0x150];
    GUI::DragonAgeGUISystem* guiSystem;
    char pad4[0x1ac - 0x15c];
    AIMaster* aiMaster;
    GroupHostility* scriptBackend;
    char pad5[0x2b8 - 0x1b4];
    unsigned int moduleId;
};

// FUNCTION: 0x005D6A50
void CClientExoApp::UnloadModule()
{
    CCModule* module = GetModule();
    if (module == 0) {
        return;
    }
    guiSystem->vfunc10();
    module->vfunc0(1);
    moduleId = 0xffffffff;
    aiMaster->ClearEvents();
    if (stubObject == 0) {
        moduleResourceManager->Clear();
    }
    UnloadModuleResources();
    GroupHostility* gh = scriptBackend;
    if (gh != 0) {
        gh->~GroupHostility();
        operator_delete(gh);
        scriptBackend = 0;
    }
    if (GetLoadingData() != 0) {
        if (*(char*)((int)GetLoadingData() + 0x68) != 0) {
            goto skip;
        }
    }
    {
        SaveGame* sg = saveGame;
        if (sg != 0) {
            sg->~SaveGame();
            operator_delete(sg);
            saveGame = 0;
        }
    }
skip:
    AbilityChains::Clear();
    Animation::AnimationManager* am = Animation::AnimationManager::Get();
    am->FlushCache();
    GameMode::SendTimeInModesTelemetry();
}
