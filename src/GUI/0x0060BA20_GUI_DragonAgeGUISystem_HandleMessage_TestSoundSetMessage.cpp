#include "SmartData/Attribute.h"
class CCCreature {
public:
    bool PlaySoundSet(int soundSetId, float volume, bool flag);
};

namespace GUI {
class GUICharGen {
public:
    static char typeinfo;
};

class GUIScene {
public:
    static char typeinfo;
};

class DragonAgeGUISystem {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~DragonAgeGUISystem();
    virtual bool Initialize(void* arg);
    virtual void vf18();
    virtual void Shutdown();
    virtual void Update();
    virtual void CacheInGameScenes();
    virtual void Unload();
    virtual void SetGuiVisible();
    virtual void SceneIdByName();
    virtual void ShowScene(unsigned int sceneId);
    virtual void CloseScene(int sceneId);
    virtual void HideScene(int sceneId);
    virtual void PopAllFullScreens();
    virtual void OpenScreen();
    virtual void CloseScreen();
    virtual void HideScreen();
    virtual void CacheScene();
    virtual void UncacheScene();
    virtual void InvokeOnScene(int sceneId, void* function, void* argument);
    virtual void DisplayStatusMessage(void* text, int colour);
    virtual void* Scene(int sceneId);
    bool HandleMessage_TestSoundSetMessage(void* message);
};
}

void* __cdecl __RTDynamicCast(void* inptr, long vfDelta, void* srcType, void* targetType, int isReference);

// FUNCTION: 0x0060BA20
bool GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage(void* message)
{
    GUIScene* scene = (GUIScene*)__RTDynamicCast(Scene(1), 0, &GUIScene::typeinfo, &GUICharGen::typeinfo, 0);
    if (scene != 0) {
        SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* attr = (SmartData::Attribute<void*, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(*(char**)((char*)scene + 0x110) + 0x5c);
        CCCreature* creature = (CCCreature*)attr->Get();
        if (creature != 0) {
            creature->PlaySoundSet(((int*)message)[1], 1.0f, true);
            return true;
        }
    }
    return false;
}
