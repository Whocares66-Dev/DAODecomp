#include "GUI/DragonAgeGUISystem.h"
#include "GUI/GUIScene.h"
#include "GUI/ScaleformManager.h"
#include "GUI/GUIAchievementUnlocked.h"
#include "GameModeGUI.h"
#include "GameModeCharGen.h"
#include "GameModeController.h"
#include "SaveGame.h"
#include "CClientExoApp.h"
#include "CCArea.h"
#include <math.h>
#include <xmmintrin.h>
#include "Math/Vector4f.h"
#include "GUI/GUISystem.h"
#include "ECBase/ECDynArray.h"
#include "FloatyLayer.h"
#include "GUI/UpdateFloatyLayerStageSizeMessage.h"
#include "GUI/GUIJournal.h"
#include "GUI/GoToCodexMessage.h"
#include "SetFullScreenGUIMessage.h"
#include "MessageRegistry.h"
#include "GUI/GoToJournalPRCTabMessage.h"
#include "WorldMap.h"
#include "GUI/GUICrafting.h"
#include "ShowCraftingGUIMessage.h"
#include "GUI/ShowDialogBoxMessage.h" // verified class header (tools/adopt.py)
#include "HideFullScreenGUIMessage.h" // verified class header (tools/adopt.py)
#include "SetFullScreenGUIMessage.h" // verified class header (tools/adopt.py)
#include "ToggleFullScreenGUIMessage.h"
#include "HideGUIScreenMessage.h"
#include "PushGUIScreenMessage.h"
#include "CycleFullScreenGUILeftMessage.h"
#include "CycleFullScreenGUIRightMessage.h"
#include "MessageRegistry.h" // verified class header (tools/adopt.py)
#include "GUI/HideInventoryGUIMessage.h" // verified class header (tools/adopt.py)
#include "GUI/GoToQuestMessage.h"
#include <vector>
#include <LocString.h>
#include "CCParty.h"
#include "GUI/ShowInventoryGUIMessage.h" // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "Messages/Private/MessageHandler.h"
#include "IGUISystem.h"
#include "ToggleMainInterfaceMessage.h"
#include "Messages/MessageReceiver.h"
#include "DisplayContextMenuMessage.h"
#include "HideContextMenuMessage.h"
#include "GUI/HideInventoryGUIMessage.h"
#include <string.h>
#include "GUI/ShowJournalGUIMessage.h"
#include "GUI/HideJournalGUIMessage.h"
#include "GUI/ShowCharGenGUIMessage.h"
#include "GUI/ShowContainerGUIMessage.h"
#include "GUI/GoToForumsMessage.h"
#include "GUI/GoToOnlineProfileMessage.h"
#include "GUI/TestSoundSetMessage.h"
#include "SelectNextCharacterMessage.h"
#include "DisplayLastFullScreenGUIMessage.h"
#include "GameModeData.h"  // verified class header (tools/adopt.py)
#include "GameMode.h"
#include "Stub.h"

struct CModuleSub {
    char pad0[0x88];
    int unk88;
};

class CCModule {
public:
    char pad0[0x498];
    CModuleSub* unk498;
};

class CCParty;
class CCCreature {
public:
    char pad0[0x604];
    Stub isSummonedCreature;
    int GetSummonEffectObject();
};

namespace Messages
{

}

namespace GUI
{

}

namespace Messages
{
bool Send(const Messages::Message& message, void* target); // 0x004D20C0
}

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

class PopupSubObject
{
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
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int arg);
};

namespace GUI
{
class GUIPopupLayer
{
public:
    void SetPopupData(void* popupData);
    int pad0[0x4c];
    PopupSubObject sub130;
};
}

namespace Messages
{
bool Send(void* param_1, void* param_2);
}

namespace Messages
{

}

struct ShowContainerGUIMessageData {
    int vf0;
    int unk4;
    bool unk8;
};

struct InventoryMessage {
    GUI::ShowInventoryGUIMessage message;
    __forceinline InventoryMessage(int container, bool show)
    {
        message.unk4 = true;
        message.unk8 = container;
        message.unkC = show;
    }
};

Messages::ClassInfo Messages::Message::s_classInfo;
Messages::ClassInfo Messages::GameMessage::s_classInfo;
Messages::ClassInfo SetFullScreenGUIMessage::s_classInfo;
unsigned int Messages::GameMessage::GetType::s_guard;
unsigned int SetFullScreenGUIMessage::GetType::s_guard;
inline Messages::Private::MessageHandler::MessageHandler() { }
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage>
    FullScreenHandler;
template <> inline FullScreenHandler::MemberFunctionMessageHandler() { }
__forceinline FullScreenHandler* ConstructHandler(
    FullScreenHandler* h, bool (GUI::DragonAgeGUISystem::*callback)(const SetFullScreenGUIMessage&))
{
    h->FullScreenHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const SetFullScreenGUIMessage&)>(&h->handlerFn) = callback;
    return h;
}

#pragma warning(disable : 4716)

template <> bool std::vector<unsigned int>::empty() const;

template <> void std::vector<unsigned int>::push_back(const unsigned int& value);

// From src/GUI/0x006065B0_GUI_DragonAgeGUISystem_Shutdown.cpp

// FUNCTION: 0x006065B0
void GUI::DragonAgeGUISystem::Shutdown()
{
    GUISystem::Shutdown();
}

// From src/GUI/0x006065C0_GUI_DragonAgeGUISystem_CacheInGameScenes.cpp
// FUNCTION: 0x006065C0
void GUI::DragonAgeGUISystem::CacheInGameScenes()
{
    scaleformManager->PreloadSharedAtlases();
    CacheScene(8);
    CacheScene(0x3b);
    CacheScene(0x3c);
    CacheScene(0x2f);
    CacheScene(0x28);
    CacheScene(0x1c);
    CacheScene(0x2a);
    CacheScene(0x2b);
    CacheScene(0x29);
    CacheScene(0x2c);
    CacheScene(0x37);
}

// From src/GUI/0x00606650_GUI_DragonAgeGUISystem_CloseScene.cpp
// FUNCTION: 0x00606650
bool GUI::DragonAgeGUISystem::CloseScene(int sceneId)
{
    if (sceneId != -1) {
        GUIScene* scene = Scene(sceneId);
        if (scene != 0) {
            if (scene->shown || scene->hiddenKept) {
                scene->Close();
            }
            return true;
        }
    }
    return false;
}

// From src/GUI/0x00606690_GUI_DragonAgeGUISystem_ShowAchievementUnlocked.cpp
// FUNCTION: 0x00606690
bool GUI::DragonAgeGUISystem::ShowAchievementUnlocked(void* a, void* b, void* icon, float d)
{
    bool result = false;
    GUIAchievementUnlocked* ach = static_cast<GUIAchievementUnlocked*>(Scene(0x37));
    if (ach != 0) {
        ach->SetAchievement(
            *(const ECBase::ECString*)a, *(const ECBase::ECString*)b, *(const ECBase::ECString*)icon, d);
        if (ach->IsIconLoaded()) {
            result = true;
            ShowScene(0x37);
        }
    }
    return result;
}

// From src/GUI/0x006066F0_GUI_DragonAgeGUISystem_HideScene.cpp
// FUNCTION: 0x006066F0
bool GUI::DragonAgeGUISystem::HideScene(int sceneId)
{
    if (sceneId != -1) {
        GUIScene* scene = Scene(sceneId);
        if (scene != 0) {
            scene->Hide();
            return true;
        }
    }
    return false;
}

// From src/GUI/0x00606C60_GUI_DragonAgeGUISystem_SetFollowerForGui.cpp
// FUNCTION: 0x00606C60
void GUI::DragonAgeGUISystem::SetFollowerForGui(int followerId)
{
    followerForGui = followerId;
}

// From src/GUI/0x00606CA0_GUI_DragonAgeGUISystem_ShowHud.cpp
// FUNCTION: 0x00606CA0
void GUI::DragonAgeGUISystem::ShowHud()
{
    ShowScene(0x2f);
    ShowScene(0x28);
    ShowScene(0x1c);
    ShowScene(0x2a);
    ShowScene(0x2b);
    ShowScene(0x29);
    ShowScene(0x2c);
}

// From src/GUI/0x00606CF0_GUI_DragonAgeGUISystem_CloseHud.cpp
// FUNCTION: 0x00606CF0
void GUI::DragonAgeGUISystem::CloseHud()
{
    CloseContextMenu();
    CloseScene(0x2f);
    CloseScene(0x28);
    CloseScene(0x1c);
    CloseScene(0x2a);
    CloseScene(0x2b);
    CloseScene(0x29);
    CloseScene(0x2c);
}

// From src/GUI/0x00606D50_GUI_DragonAgeGUISystem_HideHud.cpp
// FUNCTION: 0x00606D50
void GUI::DragonAgeGUISystem::HideHud()
{
    CloseContextMenu();
    HideScene(0x2f);
    HideScene(0x28);
    HideScene(0x1c);
    HideScene(0x2a);
    HideScene(0x2b);
    HideScene(0x29);
    HideScene(0x2c);
}

// From src/GUI/0x00606DB0_GUI_DragonAgeGUISystem_IsFullScreenPanelShown.cpp
// FUNCTION: 0x00606DB0
int GUI::DragonAgeGUISystem::IsFullScreenPanelShown()
{
    if (((GUIScene*)Scene(0))->shown == false && ((GUIScene*)Scene(0x2e))->shown == false
        && ((GUIScene*)Scene(8))->shown == false && ((GUIScene*)Scene(9))->shown == false
        && ((GUIScene*)Scene(10))->shown == false && ((GUIScene*)Scene(0xd))->shown == false
        && ((GUIScene*)Scene(0xf))->shown == false && ((GUIScene*)Scene(0x10))->shown == false
        && ((GUIScene*)Scene(0x16))->shown == false && ((GUIScene*)Scene(0x17))->shown == false
        && ((GUIScene*)Scene(0x20))->shown == false && ((GUIScene*)Scene(0x26))->shown == false)
        return 0;
    return 1;
}

// From src/GUI/0x0060B200_GUI_DragonAgeGUISystem_FinishFullScreenGUIForMode.cpp
// FUNCTION: 0x0060B200
void GUI::DragonAgeGUISystem::FinishFullScreenGUIForMode()
{
    GameModeController* gmc = g_clientExoApp->gameModeController;
    switch (gmc->currentMode) {
    case 3: {
        GameModeGUI* gui = static_cast<GameModeGUI*>(gmc->modes[3]);
        if (gui != 0) {
            gui->SetFinished();
        }
        break;
    }
    case 0xb: {
        GameModeCharGen* cg = static_cast<GameModeCharGen*>(gmc->modes[0xb]);
        if (cg != 0) {
            SaveGame* sg = g_clientExoApp->saveGame;
            if (sg != 0 && sg->CreateCharacterFolder()) {
                cg->RefreshPaperdoll();
                cg->SetFinished();
            }
        }
        break;
    }
    }
}

// From src/GUI/0x0060BDE0_GUI_DragonAgeGUISystem_ClampToMapRadius.cpp
// FUNCTION: 0x0060BDE0
float* GUI::DragonAgeGUISystem::ClampToMapRadius(
    float* out, float x, float y, float cx, float cy, float radius, bool* inside)
{
    float local_34 = x;
    float local_38 = y;
    float local_3c = 0.0f;
    bool bVar3 = true;
    if (radius > local_3c) {
        Math::Vector4f a;
        Math::Vector4f b;
        a.x = x;
        a.y = y;
        a.z = local_3c;
        b.x = cx;
        b.y = cy;
        b.z = 0.0f;
        CCArea* areaRaw = g_clientExoApp->GetControlledCreatureArea();
        _mm_store_ps(&a.x, _mm_sub_ps(_mm_load_ps(&a.x), _mm_load_ps(&b.x)));
        b.v = a.v;
        float dx = b.x;
        float dy = b.y;
        CCArea* area = areaRaw;
        float d2 = (dx * dx + dy * dy) + b.z * b.z;
        float dist = (float)sqrt((double)d2);
        dist = dist * area->minimapScale;
        if (dist < radius + 5.0) {
            bVar3 = true;
        } else {
            bVar3 = false;
            local_34 = ((x - cx) / dist) * radius + cx;
            local_38 = ((y - cy) / dist) * radius + cy;
            float fy = y - cy;
            float fx = x - cx;
            float ang = (float)atan2((double)fy, (double)fx);
            float m = (float)(ang * 57.29577791868205);
            local_3c = (float)(m + 90.0);
        }
    }
    *inside = bVar3;
    out[0] = local_34;
    out[1] = local_38;
    out[2] = local_3c;
    return out;
}

// From src/GUI/0x0060EBD0_GUI_DragonAgeGUISystem_Unload.cpp
// FUNCTION: 0x0060EBD0
void GUI::DragonAgeGUISystem::Unload()
{
    CloseScene(0x29);
    SetAllGuiHighlights(false);
    UncacheAllScenes();
}

// From src/GUI/0x0060F240_GUI_DragonAgeGUISystem_PopAllFullScreens.cpp
// FUNCTION: 0x0060F240
void GUI::DragonAgeGUISystem::PopAllFullScreens()
{
    if (!fullScreens.empty()) {
        do {
            PopFullScreen();
        } while (!fullScreens.empty());
    }
}

// From src/GUI/0x0060FAC0_GUI_DragonAgeGUISystem_HideAndUnstack.cpp
// FUNCTION: 0x0060FAC0
void GUI::DragonAgeGUISystem::HideAndUnstack(unsigned int sceneId)
{
    CloseScene(sceneId);
    fullScreens.RemoveValue(sceneId);
}

// From src/GUI/0x00610660_GUI_DragonAgeGUISystem_DragonAgeGUISystem_constGUI_DragonAgeGUISystem.cpp
// FUNCTION: 0x00610660
GUI::DragonAgeGUISystem::DragonAgeGUISystem(const DragonAgeGUISystem& other)
    : GUISystem()
    , attr138(0)
    , attr148(false)
    , selectedChar(0u)
    , attr16c(ECBase::ECString())
    , attr194(false)
    , attr1a4(0)
    , attr1b4(ECBase::ECDynArray<HighlightInfo*>(0))
    , fullScreenRing(0u)
    , fullScreens(0u)
    , str1fc()
    , str218()
    , attr238(false)
    , attr248(0u)
    , attr258(0)
    , attr268(false)
{
}

// From src/GUI/0x00610820_GUI_DragonAgeGUISystem_ShowStartMenu.cpp
// FUNCTION: 0x00610820
void GUI::DragonAgeGUISystem::ShowStartMenu()
{
    ShowScene(0x12);
}

// From src/GUI/0x00610830_GUI_DragonAgeGUISystem_CloseStartMenu.cpp
// FUNCTION: 0x00610830
void GUI::DragonAgeGUISystem::CloseStartMenu()
{
    CloseScene(0x12);
}

// From src/GUI/0x00610840_GUI_DragonAgeGUISystem_ShowLoading.cpp
// FUNCTION: 0x00610840
void GUI::DragonAgeGUISystem::ShowLoading()
{
    ShowScene(14);
}

// From src/GUI/0x00610850_GUI_DragonAgeGUISystem_CloseLoading.cpp
// FUNCTION: 0x00610850
void GUI::DragonAgeGUISystem::CloseLoading()
{
    CloseScene(0xe);
}

// From src/GUI/0x00610860_GUI_DragonAgeGUISystem_ShowConversation.cpp
// FUNCTION: 0x00610860
void GUI::DragonAgeGUISystem::ShowConversation()
{
    ShowScene(4);
}

// From src/GUI/0x00610870_GUI_DragonAgeGUISystem_CloseConversation.cpp
// FUNCTION: 0x00610870
void GUI::DragonAgeGUISystem::CloseConversation()
{
    CloseScene(4);
}

// From src/GUI/0x00610880_GUI_DragonAgeGUISystem_ShowSlideshow.cpp
// FUNCTION: 0x00610880
void GUI::DragonAgeGUISystem::ShowSlideshow()
{
    ShowScene(0x30);
}

// From src/GUI/0x00610890_GUI_DragonAgeGUISystem_CloseSlideshow.cpp
// FUNCTION: 0x00610890
void GUI::DragonAgeGUISystem::CloseSlideshow()
{
    CloseScene(0x30);
}

// From src/GUI/0x006108A0_GUI_DragonAgeGUISystem_ShowCutscene.cpp
// FUNCTION: 0x006108A0
void GUI::DragonAgeGUISystem::ShowCutscene()
{
    ShowScene(5);
}

// From src/GUI/0x006108B0_GUI_DragonAgeGUISystem_CloseCutscene.cpp
// FUNCTION: 0x006108B0
void GUI::DragonAgeGUISystem::CloseCutscene()
{
    CloseScene(5);
}

// From src/GUI/0x006108C0_GUI_DragonAgeGUISystem_ShowContextMenu.cpp
// FUNCTION: 0x006108C0
void GUI::DragonAgeGUISystem::ShowContextMenu()
{
    ShowScene(3);
}

// From src/GUI/0x006108D0_GUI_DragonAgeGUISystem_CloseContextMenu.cpp
// FUNCTION: 0x006108D0
void GUI::DragonAgeGUISystem::CloseContextMenu()
{
    CloseScene(3);
}

// From src/GUI/0x006108E0_GUI_DragonAgeGUISystem_ShowSceneId2.cpp
// FUNCTION: 0x006108E0
void GUI::DragonAgeGUISystem::ShowSceneId2()
{
    ShowScene(2);
}

// From src/GUI/0x006108F0_GUI_DragonAgeGUISystem_CloseSceneId2.cpp
// FUNCTION: 0x006108F0
void GUI::DragonAgeGUISystem::CloseSceneId2()
{
    CloseScene(2);
}

// From src/GUI/0x00610900_GUI_DragonAgeGUISystem_ShowInventory.cpp
// FUNCTION: 0x00610900
void GUI::DragonAgeGUISystem::ShowInventory()
{
    ShowScene(8);
}

// From src/GUI/0x00610910_GUI_DragonAgeGUISystem_CloseInventory.cpp
// FUNCTION: 0x00610910
void GUI::DragonAgeGUISystem::CloseInventory()
{
    CloseScene(8);
}

// From src/GUI/0x00610920_GUI_DragonAgeGUISystem_ShowJournal.cpp
// FUNCTION: 0x00610920
void GUI::DragonAgeGUISystem::ShowJournal()
{
    ShowScene(9);
}

// From src/GUI/0x00610930_GUI_DragonAgeGUISystem_CloseJournal.cpp
// FUNCTION: 0x00610930
void GUI::DragonAgeGUISystem::CloseJournal()
{
    CloseScene(9);
}

// From src/GUI/0x00610940_GUI_DragonAgeGUISystem_ShowSpellsTalents.cpp
// FUNCTION: 0x00610940
void GUI::DragonAgeGUISystem::ShowSpellsTalents()
{
    ShowScene(10);
}

// From src/GUI/0x00610950_GUI_DragonAgeGUISystem_CloseSpellsTalents.cpp
// FUNCTION: 0x00610950
void GUI::DragonAgeGUISystem::CloseSpellsTalents()
{
    CloseScene(10);
}

// From src/GUI/0x00610960_GUI_DragonAgeGUISystem_ShowSkills.cpp
// FUNCTION: 0x00610960
void GUI::DragonAgeGUISystem::ShowSkills()
{
    ShowScene(0xd);
}

// From src/GUI/0x00610970_GUI_DragonAgeGUISystem_CloseSkills.cpp
// FUNCTION: 0x00610970
void GUI::DragonAgeGUISystem::CloseSkills()
{
    CloseScene(0xd);
}

// From src/GUI/0x00610980_GUI_DragonAgeGUISystem_ShowOptions.cpp
// FUNCTION: 0x00610980
void GUI::DragonAgeGUISystem::ShowOptions()
{
    ShowScene(0x11);
}

// From src/GUI/0x00610990_GUI_DragonAgeGUISystem_CloseOptions.cpp
// FUNCTION: 0x00610990
void GUI::DragonAgeGUISystem::CloseOptions()
{
    CloseScene(0x11);
}

// From src/GUI/0x006109A0_GUI_DragonAgeGUISystem_ShowMap.cpp
// FUNCTION: 0x006109A0
void GUI::DragonAgeGUISystem::ShowMap()
{
    ShowScene(0xf);
}

// From src/GUI/0x006109B0_GUI_DragonAgeGUISystem_CloseMap.cpp
// FUNCTION: 0x006109B0
void GUI::DragonAgeGUISystem::CloseMap()
{
    CloseScene(0xf);
}

// From src/GUI/0x006109C0_GUI_DragonAgeGUISystem_ShowWorldMap.cpp
// FUNCTION: 0x006109C0
void GUI::DragonAgeGUISystem::ShowWorldMap()
{
    ShowScene(0x10);
}

// From src/GUI/0x006109D0_GUI_DragonAgeGUISystem_CloseWorldMap.cpp
// FUNCTION: 0x006109D0
void GUI::DragonAgeGUISystem::CloseWorldMap()
{
    CloseScene(0x10);
}

// From src/GUI/0x006109E0_GUI_DragonAgeGUISystem_ShowFadeMap.cpp
// FUNCTION: 0x006109E0
void GUI::DragonAgeGUISystem::ShowFadeMap()
{
    ShowScene(0x1f);
}

// From src/GUI/0x006109F0_GUI_DragonAgeGUISystem_CloseFadeMap.cpp
// FUNCTION: 0x006109F0
void __thiscall GUI::DragonAgeGUISystem::CloseFadeMap()
{
    CloseScene(0x1f);
}

// From src/GUI/0x00610A00_GUI_DragonAgeGUISystem_ShowCharacterRecord.cpp
// FUNCTION: 0x00610A00
void GUI::DragonAgeGUISystem::ShowCharacterRecord()
{
    ShowScene(0);
}

// From src/GUI/0x00610A10_GUI_DragonAgeGUISystem_CloseCharacterRecord.cpp
// FUNCTION: 0x00610A10
void GUI::DragonAgeGUISystem::CloseCharacterRecord()
{
    CloseScene(0);
}

// From src/GUI/0x00610A20_GUI_DragonAgeGUISystem_ShowCharGen.cpp
// FUNCTION: 0x00610A20
void GUI::DragonAgeGUISystem::ShowCharGen()
{
    ShowScene(1);
}

// From src/GUI/0x00610A30_GUI_DragonAgeGUISystem_CloseCharGen.cpp
// FUNCTION: 0x00610A30
void GUI::DragonAgeGUISystem::CloseCharGen()
{
    CloseScene(1);
}

// From src/GUI/0x00610A40_GUI_DragonAgeGUISystem_ShowLevelUp.cpp
// FUNCTION: 0x00610A40
void GUI::DragonAgeGUISystem::ShowLevelUp()
{
    ShowScene(0x2e);
}

// From src/GUI/0x00610A50_GUI_DragonAgeGUISystem_CloseLevelUp.cpp
// FUNCTION: 0x00610A50
void GUI::DragonAgeGUISystem::CloseLevelUp()
{
    CloseScene(0x2e);
}

// From src/GUI/0x00610A60_GUI_DragonAgeGUISystem_ShowChanters.cpp
// FUNCTION: 0x00610A60
void GUI::DragonAgeGUISystem::ShowChanters()
{
    ShowScene(0x16);
}

// From src/GUI/0x00610A70_GUI_DragonAgeGUISystem_CloseChanters.cpp
// FUNCTION: 0x00610A70
void GUI::DragonAgeGUISystem::CloseChanters()
{
    CloseScene(0x16);
}

// From src/GUI/0x00610A80_GUI_DragonAgeGUISystem_ShowDeathScreen.cpp
// FUNCTION: 0x00610A80
void GUI::DragonAgeGUISystem::ShowDeathScreen()
{
    ShowScene(0x13);
}

// From src/GUI/0x00610A90_GUI_DragonAgeGUISystem_CloseDeathScreen.cpp
// FUNCTION: 0x00610A90
bool GUI::DragonAgeGUISystem::CloseDeathScreen()
{
    return CloseScene(0x13);
}

// From src/GUI/0x00610AA0_GUI_DragonAgeGUISystem_ShowTactics.cpp
// FUNCTION: 0x00610AA0
bool GUI::DragonAgeGUISystem::ShowTactics()
{
    return ShowScene(0x17);
}

// From src/GUI/0x00610AB0_GUI_DragonAgeGUISystem_CloseTactics.cpp
// FUNCTION: 0x00610AB0
bool GUI::DragonAgeGUISystem::CloseTactics()
{
    return CloseScene(0x17);
}

// From src/GUI/0x00610AC0_GUI_DragonAgeGUISystem_ShowPartyPicker.cpp
// FUNCTION: 0x00610AC0
bool GUI::DragonAgeGUISystem::ShowPartyPicker()
{
    return ShowScene(0x1b);
}

// From src/GUI/0x00610AD0_GUI_DragonAgeGUISystem_ClosePartyPicker.cpp
// FUNCTION: 0x00610AD0
bool GUI::DragonAgeGUISystem::ClosePartyPicker()
{
    return CloseScene(0x1b);
}

// From src/GUI/0x00610B10_GUI_DragonAgeGUISystem_GetClassInfo.cpp
// FUNCTION: 0x00610B10
Messages::ClassInfo* GUI::DragonAgeGUISystem::GetClassInfo()
{
    return StaticClassInfo();
}

// From src/GUI/0x00610CE0_GUI_DragonAgeGUISystem_ShowAndPushScene.cpp
// FUNCTION: 0x00610CE0
void GUI::DragonAgeGUISystem::ShowAndPushScene(unsigned int sceneId)
{
    if (fullScreenRing.VectorContains(sceneId))
        lastRingFullScreen = sceneId;
    ShowScene(sceneId);
    fullScreens.push_back(sceneId);
}

// From src/GUI/0x006116B0_GUI_DragonAgeGUISystem_Clone.cpp
// FUNCTION: 0x006116B0
SmartData::SmartObject* GUI::DragonAgeGUISystem::Clone()
{
    return new DragonAgeGUISystem(*this);
}

// From src/GUI/0x00611740_GUI_DragonAgeGUISystem_ShowOnlyFullScreen.cpp
// FUNCTION: 0x00611740
void GUI::DragonAgeGUISystem::ShowOnlyFullScreen(unsigned int sceneId)
{
    while (!fullScreens.empty()) {
        PopFullScreen();
    }
    ShowAndPushScene(sceneId);
}

// From src/GUI/0x00616990_GUI_DragonAgeGUISystem_RegisterClass.cpp
// FUNCTION: 0x00616990
int GUI::DragonAgeGUISystem::RegisterClass()
{
    if (StaticClassInfo()->id == -1) {
        GUISystem::RegisterClass();
        DragonAgeGUISystem::RegisterMessageHandlers();
    }
}

// From src/GUI/0x00606720_GUI_DragonAgeGUISystem_HandleMessage_ToggleMainInterfaceMessage.cpp
// FUNCTION: 0x00606720
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage(const ::ToggleMainInterfaceMessage& message)
{
    if (mainInterfaceOn)
        HideHud();
    else
        ShowHud();
    mainInterfaceOn = !mainInterfaceOn;
    return true;
}

// From src/GUI/0x00606750_GUI_DragonAgeGUISystem_HandleMessage_DisplayContextMenuMessage.cpp
// FUNCTION: 0x00606750
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayContextMenuMessage(const ::DisplayContextMenuMessage& message)
{
    ShowScene(3);
    return true;
}

// From src/GUI/0x00606760_GUI_DragonAgeGUISystem_HandleMessage_HideContextMenuMessage.cpp
// FUNCTION: 0x00606760
bool GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage(const ::HideContextMenuMessage& message)
{
    CloseScene(3);
    return true;
}

// From src/GUI/0x00606770_GUI_DragonAgeGUISystem_HandleMessage_HideInventoryGUIMessage.cpp
// FUNCTION: 0x00606770
bool GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage(const ::GUI::HideInventoryGUIMessage& message)
{
    CloseScene(8);
    return true;
}

// From src/GUI/0x00606780_GUI_DragonAgeGUISystem_HandleMessage_ShowJournalGUIMessage.cpp
// FUNCTION: 0x00606780
bool GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage(const ::GUI::ShowJournalGUIMessage& message)
{
    ShowScene(9);
    return true;
}

// From src/GUI/0x00606790_GUI_DragonAgeGUISystem_HandleMessage_HideJournalGUIMessage.cpp
// FUNCTION: 0x00606790
bool GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage(const ::GUI::HideJournalGUIMessage& message)
{
    CloseScene(9);
    return true;
}

// From src/GUI/0x006067A0_GUI_DragonAgeGUISystem_HandleMessage_ShowCharGenGUIMessage.cpp
// FUNCTION: 0x006067A0
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage(const ::GUI::ShowCharGenGUIMessage& message)
{
    ShowScene(1);
    return true;
}

// From src/GUI/0x006067B0_GUI_DragonAgeGUISystem_HandleMessage_HideCharGenGUIMessage.cpp
// FUNCTION: 0x006067B0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCharGenGUIMessage(const ::GUI::HideCharGenGUIMessage& message)
{
    CloseScene(1);
    return true;
}

// From src/GUI/0x00606840_GUI_DragonAgeGUISystem_HandleMessage_UpdateFloatyLayerStageSizeMessage.cpp
// FUNCTION: 0x00606840
bool GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage(
    const UpdateFloatyLayerStageSizeMessage& message)
{
    FloatyLayer* layer = FloatyLayer::Get();
    if (layer != 0) {
        int h = message.unk8;
        int w = message.unk4;
        layer->stageWidth = w;
        layer->stageHeight = h;
    }
    return true;
}

// From src/GUI/0x00606910_GUI_DragonAgeGUISystem_HandleMessage_GoToCodexMessage.cpp
// FUNCTION: 0x00606910
bool GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage(const ::GUI::GoToCodexMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToCodex(message.text);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From src/GUI/0x006069C0_GUI_DragonAgeGUISystem_HandleMessage_GoToJournalPRCTabMessage.cpp
// FUNCTION: 0x006069C0
bool GUI::DragonAgeGUISystem::HandleMessage_GoToJournalPRCTabMessage(const ::GUI::GoToJournalPRCTabMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToJournalPRCTab(message.name);
    }
    Messages::Send(&SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From src/GUI/0x0060B260_GUI_DragonAgeGUISystem_HandleMessage_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x0060B260
bool GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage(const ::SetFullScreenGUIMessage& message)
{
    int screenId = SceneIdByName(message.name);
    if (screenId != -1) {
        WorldMap* worldMap = g_clientExoApp->GetWorldMap();
        if (screenId == 0x10 && worldMap != 0) {
            if (worldMap->GetGuiStatus() == 0) {
                return true;
            }
        }
        g_clientExoApp->SetGameMode(3, 0, 0);
        GameModeGUI* gm = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
        if (gm != 0) {
            gm->SetScreen(screenId);
        }
    } else {
        PopAllFullScreens();
    }
    return true;
}

// From src/GUI/0x0060B2E0_GUI_DragonAgeGUISystem_HandleMessage_HideFullScreenGUIMessage.cpp
// FUNCTION: 0x0060B2E0
bool GUI::DragonAgeGUISystem::HandleMessage_HideFullScreenGUIMessage(const ::HideFullScreenGUIMessage& message)
{
    FinishFullScreenGUIForMode();
    PopAllFullScreens();
    return true;
}

// From src/GUI/0x0060B300_GUI_DragonAgeGUISystem_HandleMessage_ShowCraftingGUIMessage.cpp
// FUNCTION: 0x0060B300
bool GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage(const ::ShowCraftingGUIMessage& message)
{
    GUICrafting* crafting = static_cast<GUICrafting*>(Scene(0x26));
    if (crafting != 0) {
        unsigned int value = message.unk4;
        crafting->GUICrafting_data.Set(value);
        if (!crafting->shown) {
            HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(L"Crafting"));
        }
    }
    return true;
}

// From src/GUI/0x0060BA80_GUI_DragonAgeGUISystem_ShowPendingDialogBox.cpp
// FUNCTION: 0x0060BA80
bool GUI::DragonAgeGUISystem::ShowPendingDialogBox()
{
    GameModeGUI* gm;
    bool result = false;
    if (popupPending) {
        result = true;
        popupPending = false;
        dialogBoxUp = true;
        GameModeController* gmc = g_clientExoApp->gameModeController;
        int mode = gmc->currentMode;
        if (mode != 3 && mode != 8 && mode != 0xb && mode != 2) {
            g_clientExoApp->SetGameMode(3, 0, 0);
            gmc = g_clientExoApp->gameModeController;
            gm = static_cast<GameModeGUI*>(gmc->modes[3]);
            if (gm)
                gm->SetScreen(0x1e);
        }
        GUI::ShowDialogBoxMessage msg;
        Messages::Send(&msg, this);
    }
    return result;
}

// From src/GUI/0x0060F270_GUI_DragonAgeGUISystem_HandleMessage_PopGUIScreenMessage.cpp
// FUNCTION: 0x0060F270
bool GUI::DragonAgeGUISystem::HandleMessage_PopGUIScreenMessage(const ::PopGUIScreenMessage& message)
{
    PopFullScreen();
    if (fullScreens.empty()) {
        FinishFullScreenGUIForMode();
    }
    return false;
}

// From src/GUI/0x0060F2A0_GUI_DragonAgeGUISystem_HandleMessage_ToggleFullScreenGUIMessage.cpp
// FUNCTION: 0x0060F2A0
bool GUI::DragonAgeGUISystem::HandleMessage_ToggleFullScreenGUIMessage(const ::ToggleFullScreenGUIMessage& message)
{
    unsigned int id = (unsigned int)SceneIdByName(message.name);
    if (id != 0xffffffff) {
        if (fullScreens.InlineSize() != 0) {
            if (fullScreens.Back() == id) {
                HideFullScreenGUIMessage msg;
                HandleMessage_HideFullScreenGUIMessage(msg);
                return true;
            }
        }
        HandleMessage_SetFullScreenGUIMessage(SetFullScreenGUIMessage(message.name));
        return true;
    }
    return false;
}

// From src/GUI/0x0060F3B0_GUI_DragonAgeGUISystem_HandleMessage_SelectNextCharacterMessage.cpp
// FUNCTION: 0x0060F3B0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage(const ::SelectNextCharacterMessage& message)
{
    SelectAdjacentCharacter(1);
    return true;
}

// From src/GUI/0x0060F3C0_GUI_DragonAgeGUISystem_HandleMessage_SelectPreviousCharacterMessage.cpp
// FUNCTION: 0x0060F3C0
bool GUI::DragonAgeGUISystem::HandleMessage_SelectPreviousCharacterMessage(
    const ::SelectPreviousCharacterMessage& message)
{
    SelectAdjacentCharacter(-1);
    return true;
}

// From src/GUI/0x0060FAF0_GUI_DragonAgeGUISystem_HandleMessage_HideGUIScreenMessage.cpp
// FUNCTION: 0x0060FAF0
bool GUI::DragonAgeGUISystem::HandleMessage_HideGUIScreenMessage(const ::HideGUIScreenMessage& message)
{
    int id = SceneIdByName(message.screenNameStr);
    if (id != -1) {
        HideAndUnstack(id);
        if (fullScreens.empty()) {
            GameModeGUI* gui = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
            if (gui != 0) {
                gui->SetFinished();
                return true;
            }
        }
    }
    return false;
}

// From src/GUI/0x0060FB50_GUI_DragonAgeGUISystem_HandleMessage_DialogBoxClosedMessage.cpp
// FUNCTION: 0x0060FB50
bool GUI::DragonAgeGUISystem::HandleMessage_DialogBoxClosedMessage(const ::GUI::DialogBoxClosedMessage& message)
{
    unsigned int id = 0x1e;
    fullScreens.RemoveValue(id);
    if (fullScreens.empty()) {
        GameModeGUI* gui = static_cast<GameModeGUI*>(g_clientExoApp->gameModeController->modes[3]);
        if (gui != 0) {
            gui->SetFinished();
        }
    }
    dialogBoxUp = false;
    return true;
}

// From src/GUI/0x00610D20_GUI_DragonAgeGUISystem_HandleMessage_PushGUIScreenMessage.cpp
// FUNCTION: 0x00610D20
bool GUI::DragonAgeGUISystem::HandleMessage_PushGUIScreenMessage(const ::PushGUIScreenMessage& message)
{
    unsigned int sceneId = SceneIdByName(message.name);
    if (sceneId != 0xffffffff) {
        ShowAndPushScene(sceneId);
        return true;
    }
    return false;
}

// From src/GUI/0x00611780_GUI_DragonAgeGUISystem_HandleMessage_DisplayLastFullScreenGUIMessage.cpp
// FUNCTION: 0x00611780
bool GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage(
    const ::DisplayLastFullScreenGUIMessage& message_)
{
    int message = (int)&message_;
    g_clientExoApp->SetGameMode(3, 0, 0);
    ShowOnlyFullScreen(lastRingFullScreen);
    return true;
}

// From src/GUI/0x006117B0_GUI_DragonAgeGUISystem_HandleMessage_CycleFullScreenGUILeftMessage.cpp
// FUNCTION: 0x006117B0
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage(
    const ::CycleFullScreenGUILeftMessage& message)
{
    if (fullScreens.size() == 1) {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1) {
            unsigned int r = (fullScreenRing.size() + (unsigned int)idx - 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}

// From src/GUI/0x00611890_GUI_DragonAgeGUISystem_HandleMessage_CycleFullScreenGUIRightMessage.cpp
// FUNCTION: 0x00611890
bool GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage(
    const ::CycleFullScreenGUIRightMessage& message)
{
    if (fullScreens.size() == 1) {
        int idx = fullScreenRing.IndexOf(fullScreens[0]);
        if (idx != -1) {
            unsigned int r = ((unsigned int)idx + 1U) % fullScreenRing.size();
            ShowOnlyFullScreen(fullScreenRing[r]);
        }
    }
    return true;
}

// From src/GUI/0x00616780_GUI_DragonAgeGUISystem_RegisterMessageHandlers.cpp
// FUNCTION: 0x00616780
void GUI::DragonAgeGUISystem::RegisterMessageHandlers()
{
    DragonAgeGUISystem* self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_InvokeCallbackMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_PopGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_PushGUIScreenMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SetFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ToggleMainInterfaceMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ToggleFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DisplayLastFullScreenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUIRightMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_CycleFullScreenGUILeftMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DisplayContextMenuMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideContextMenuMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowInventoryGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideInventoryGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowJournalGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideJournalGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowCharGenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideCharGenGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowCraftingGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideCraftingGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowContainerGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_HideContainerGUIMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_UpdateFloatyLayerStageSizeMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToQuestMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToCodexMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToJournalPRCTabMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToItemMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToLevelUpMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToGuiWithFollowerMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToStoreMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToForumsMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToOnlineProfileMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_GoToForgotPasswordMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowDialogBoxMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ShowItemSplitDialogMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SelectNextCharacterMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SelectPreviousCharacterMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_SetSoundSetMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_TestSoundSetMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_StartDraggingMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_StopDraggingMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_DialogBoxClosedMessage();
    self = (DragonAgeGUISystem*)MessageRegistry::Get();
    self->RegisterHandler_ForceInventoryRefreshMessage();
}

// From src/GUI/0x006067C0_GUI_DragonAgeGUISystem_HandleMessage_HideContainerGUIMessage.cpp
// FUNCTION: 0x006067C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideContainerGUIMessage(const ::GUI::HideContainerGUIMessage& message_)
{
    void* message = (void*)&message_;
    GUI::HideInventoryGUIMessage msg;
    return HandleMessage_HideInventoryGUIMessage(msg);
}

// From src/GUI/0x00606860_GUI_DragonAgeGUISystem_HandleMessage_GoToQuestMessage.cpp
// FUNCTION: 0x00606860
bool GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage(const ::GUI::GoToQuestMessage& message)
{
    GUIJournal* journal = static_cast<GUIJournal*>(Scene(9));
    if (journal != 0) {
        journal->GoToQuest(message.text, message.flag);
    }
    Messages::Send(SetFullScreenGUIMessage(L"Journal"), this);
    return true;
}

// From src/GUI/0x00606A70_GUI_DragonAgeGUISystem_HandleMessage_GoToItemMessage.cpp
// FUNCTION: 0x00606A70
bool GUI::DragonAgeGUISystem::HandleMessage_GoToItemMessage(const ::GUI::GoToItemMessage& message)
{
    struct InventoryName {
        int storage[sizeof(ECBase::ECString) / sizeof(int)];
        __forceinline InventoryName() { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(L"Inventory"); }
        __forceinline ~InventoryName() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
        __forceinline operator const ECBase::ECString&() const { return *(const ECBase::ECString*)storage; }
    } name;
    {
        Messages::Send(&SetFullScreenGUIMessage(name), this);
    }
    return true;
}

// From src/GUI/0x00606BD0_GUI_DragonAgeGUISystem_ShowPopup.cpp
// FUNCTION: 0x00606BD0
bool GUI::DragonAgeGUISystem::ShowPopup(void* popupData)
{
    bool result = false;
    if (!popupPending && !dialogBoxUp) {
        LocString* s = (LocString*)((char*)popupData + 0x28);
        if (s->EnsureResolved()) {
            result = true;
            popupPending = true;
            GUIPopupLayer* layer = (GUI::GUIPopupLayer*)(Scene(0x1e));
            if (layer != 0) {
                layer->SetPopupData(popupData);
                layer->sub130.vf54(1);
            }
        }
    }
    return result;
}

// From src/GUI/0x00606C40_GUI_DragonAgeGUISystem_HandleMessage_ForceInventoryRefreshMessage.cpp
// FUNCTION: 0x00606C40
bool GUI::DragonAgeGUISystem::HandleMessage_ForceInventoryRefreshMessage(
    const ::GUI::ForceInventoryRefreshMessage& message_)
{
    void* message = (void*)&message_;
    void* p = Scene(8);
    if (p != 0) {
        Messages::Send(message, p);
    }
    return true;
}

// From src/GUI/0x0060B3C0_GUI_DragonAgeGUISystem_HandleMessage_HideCraftingGUIMessage.cpp
// FUNCTION: 0x0060B3C0
bool GUI::DragonAgeGUISystem::HandleMessage_HideCraftingGUIMessage(const ::HideCraftingGUIMessage& message_)
{
    void* message = (void*)&message_;
    HideFullScreenGUIMessage local;
    HandleMessage_HideFullScreenGUIMessage(local);
    return true;
}

// From src/GUI/0x0060B430_GUI_DragonAgeGUISystem_HandleMessage_GoToGuiWithFollowerMessage.cpp
// FUNCTION: 0x0060B430
bool GUI::DragonAgeGUISystem::HandleMessage_GoToGuiWithFollowerMessage(
    const ::GUI::GoToGuiWithFollowerMessage& message_)
{
    void* message = (void*)&message_;
    int* m = (int*)message;
    if (g_clientExoApp->GetParty()->IsInPartyPool(m[8])) {
        SetFollowerForGui(m[8]);
        Messages::Send(&SetFullScreenGUIMessage(*(ECBase::ECString*)((char*)message + 4)), this);
    }
    return true;
}

// From src/GUI/0x0060C670_GUI_DragonAgeGUISystem_HandleMessage_ShowContainerGUIMessage.cpp
// FUNCTION: 0x0060C670
bool GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage(const ::GUI::ShowContainerGUIMessage& message_)
{
    void* message = (void*)&message_;
    ShowContainerGUIMessageData* m = (ShowContainerGUIMessageData*)message;
    bool v8 = m->unk8;
    int v4 = m->unk4;
    InventoryMessage msg(v4, v8);
    return HandleMessage_ShowInventoryGUIMessage(msg.message);
}

// From src/GUI/0x0060CB10_GUI_DragonAgeGUISystem_RegisterHandler_SetFullScreenGUIMessage.cpp
// FUNCTION: 0x0060CB10
void GUI::DragonAgeGUISystem::RegisterHandler_SetFullScreenGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SetFullScreenGUIMessage,
        &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage>
        Handler;
    void* memory = ::operator new(sizeof(Handler));
    Handler* h;
    if (memory) {
        h = ConstructHandler(
            static_cast<Handler*>(memory), &GUI::DragonAgeGUISystem::HandleMessage_SetFullScreenGUIMessage);
    } else {
        h = 0;
    }
    if ((SetFullScreenGUIMessage::GetType::s_guard & 1) == 0) {
        SetFullScreenGUIMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SetFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            reinterpret_cast<unsigned int*>(&SetFullScreenGUIMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0060CBC0_GUI_DragonAgeGUISystem_RegisterHandler_ToggleMainInterfaceMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ToggleMainInterfaceMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage>
    Handler;
template <> inline Handler::MemberFunctionMessageHandler()
{
    bool (GUI::DragonAgeGUISystem::*callback)(const ToggleMainInterfaceMessage&)
        = &GUI::DragonAgeGUISystem::HandleMessage_ToggleMainInterfaceMessage;
    *reinterpret_cast<bool (GUI::DragonAgeGUISystem::**)(const ToggleMainInterfaceMessage&)>(&handlerFn) = callback;
}

// FUNCTION: 0x0060CBC0
void GUI::DragonAgeGUISystem::RegisterHandler_ToggleMainInterfaceMessage()
{
    Handler* h = new Handler;
    if ((ToggleMainInterfaceMessage::GetType::s_guard & 1) == 0) {
        ToggleMainInterfaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ToggleMainInterfaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ToggleMainInterfaceMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060CD20_GUI_DragonAgeGUISystem_RegisterHandler_DisplayContextMenuMessage.cpp
// Retain the receiver inheritance needed here alongside the overload catalogue.

typedef bool (GUI::DragonAgeGUISystem::*HandlerFn)(const DisplayContextMenuMessage&);
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayContextMenuMessage,
    &GUI::DragonAgeGUISystem::HandleMessage>
    ContextMenuHandler;
__forceinline void InitializeHandler(ContextMenuHandler* p, HandlerFn fp)
{
    p->ContextMenuHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<HandlerFn*>(&p->handlerFn) = fp;
}

__forceinline void InitDisplayContextMenuType()
{
    if ((DisplayContextMenuMessage::GetType::s_guard & 1) == 0) {
        DisplayContextMenuMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
}

// FUNCTION: 0x0060CD20
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayContextMenuMessage()
{
    void* storage = ::operator new(sizeof(ContextMenuHandler));
    ContextMenuHandler* h;
    if (storage) {
        InitializeHandler((ContextMenuHandler*)storage, &GUI::DragonAgeGUISystem::HandleMessage);
        h = (ContextMenuHandler*)storage;
    } else {
        h = 0;
    }
    InitDisplayContextMenuType();
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&DisplayContextMenuMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060CDD0_GUI_DragonAgeGUISystem_RegisterHandler_HideContextMenuMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, HideContextMenuMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage>
    Handler_0x0060CDD0;
template <> inline Handler_0x0060CDD0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const HideContextMenuMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideContextMenuMessage;
}

extern unsigned DAT_00C331FC;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x0060CDD0
void GUI::DragonAgeGUISystem::RegisterHandler_HideContextMenuMessage()
{
    Handler_0x0060CDD0* h = new Handler_0x0060CDD0;
    if ((DAT_00C331FC & 1) == 0) {
        DAT_00C331FC |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        HideContextMenuMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&HideContextMenuMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060CF10_GUI_DragonAgeGUISystem_RegisterHandler_HideInventoryGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideInventoryGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage>
    Handler_0x0060CF10;
template <> inline Handler_0x0060CF10::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::HideInventoryGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_HideInventoryGUIMessage;
}

// FUNCTION: 0x0060CF10
void GUI::DragonAgeGUISystem::RegisterHandler_HideInventoryGUIMessage()
{
    Handler_0x0060CF10* h = new Handler_0x0060CF10;
    if ((GUI::HideInventoryGUIMessage::GetType::s_guard & 1) == 0) {
        GUI::HideInventoryGUIMessage::GetType::s_guard |= 1;
        GUI::HideInventoryGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::HideInventoryGUIMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0060CFA0_GUI_DragonAgeGUISystem_RegisterHandler_ShowJournalGUIMessage.cpp
inline void* GUI::ShowJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages
{
namespace Private
{
    template <>
    inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowJournalGUIMessage,
        &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage>::MemberFunctionMessageHandler()
    {
        bool (GUI::DragonAgeGUISystem::*fn)(const GUI::ShowJournalGUIMessage&)
            = &GUI::DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage;
        memcpy(&handlerFn, &fn, sizeof(fn));
    }
}
}

// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, ShowJournalGUIMessage,
        &DragonAgeGUISystem::HandleMessage_ShowJournalGUIMessage>
        Handler;
    Handler* h = new Handler;
    reg->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(static_cast<ShowJournalGUIMessage*>(0)->ShowJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0060D030_GUI_DragonAgeGUISystem_RegisterHandler_HideJournalGUIMessage.cpp
inline void* GUI::HideJournalGUIMessage::GetType()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}

namespace Messages
{
namespace Private
{
    template <>
    inline MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::HideJournalGUIMessage,
        &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage>::MemberFunctionMessageHandler()
    {
        bool (GUI::DragonAgeGUISystem::*fn)(const GUI::HideJournalGUIMessage&)
            = &GUI::DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage;
        memcpy(&handlerFn, &fn, sizeof(fn));
    }
}
}

// FUNCTION: 0x0060D030
void GUI::DragonAgeGUISystem::RegisterHandler_HideJournalGUIMessage()
{
    MessageRegistry* reg = (MessageRegistry*)this;
    typedef Messages::Private::MemberFunctionMessageHandler<DragonAgeGUISystem, HideJournalGUIMessage,
        &DragonAgeGUISystem::HandleMessage_HideJournalGUIMessage>
        Handler;
    Handler* h = new Handler;
    reg->Register(reinterpret_cast<unsigned int*>(StaticClassInfo()),
        reinterpret_cast<unsigned int*>(static_cast<HideJournalGUIMessage*>(0)->HideJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(h));
}

// From src/GUI/0x0060D0C0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCharGenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowCharGenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage>
    Handler_0x0060D0C0;
template <> inline Handler_0x0060D0C0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowCharGenGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCharGenGUIMessage;
}

// FUNCTION: 0x0060D0C0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCharGenGUIMessage()
{
    Handler_0x0060D0C0* h = new Handler_0x0060D0C0;
    if ((GUI::ShowCharGenGUIMessage::GetType::s_guard & 1) == 0) {
        GUI::ShowCharGenGUIMessage::GetType::s_guard |= 1;
        GUI::ShowCharGenGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::ShowCharGenGUIMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D1E0_GUI_DragonAgeGUISystem_RegisterHandler_ShowCraftingGUIMessage.cpp
// The observer and registry headers describe different legacy vector interfaces.
// The handler header supplies callback interfaces rather than receiver layouts.

extern unsigned int DAT_00C1D264;

template <>
inline Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const ShowCraftingGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage;
}

// FUNCTION: 0x0060D1E0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowCraftingGUIMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, ShowCraftingGUIMessage,
        &GUI::DragonAgeGUISystem::HandleMessage_ShowCraftingGUIMessage>
        Handler;
    Handler* h = new Handler;
    if ((ShowCraftingGUIMessage::GetType::s_guard & 1) == 0) {
        ShowCraftingGUIMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ShowCraftingGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&ShowCraftingGUIMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D340_GUI_DragonAgeGUISystem_RegisterHandler_ShowContainerGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::ShowContainerGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage>
    Handler_0x0060D340;
template <> inline Handler_0x0060D340::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::ShowContainerGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_ShowContainerGUIMessage;
}

extern unsigned DAT_00c33358;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x0060D340
void GUI::DragonAgeGUISystem::RegisterHandler_ShowContainerGUIMessage()
{
    Handler_0x0060D340* h = new Handler_0x0060D340;
    if ((DAT_00c33358 & 1) == 0) {
        DAT_00c33358 |= 1;
        GUI::ShowContainerGUIMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::ShowContainerGUIMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0060D460_GUI_DragonAgeGUISystem_RegisterHandler_UpdateFloatyLayerStageSizeMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::UpdateFloatyLayerStageSizeMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage>
    Handler_0x0060D460;
template <> inline Handler_0x0060D460::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::UpdateFloatyLayerStageSizeMessage&);
    *reinterpret_cast<Callback*>(&handlerFn)
        = &GUI::DragonAgeGUISystem::HandleMessage_UpdateFloatyLayerStageSizeMessage;
}

// FUNCTION: 0x0060D460
void GUI::DragonAgeGUISystem::RegisterHandler_UpdateFloatyLayerStageSizeMessage()
{
    Handler_0x0060D460* h = new Handler_0x0060D460;
    if ((GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard & 1) == 0) {
        GUI::UpdateFloatyLayerStageSizeMessage::GetType::s_guard |= 1;
        GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(),
            (unsigned int*)&GUI::UpdateFloatyLayerStageSizeMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D4F0_GUI_DragonAgeGUISystem_RegisterHandler_GoToQuestMessage.cpp
// The catalog supplies callback interfaces rather than complete GUI systems.

namespace GUI
{
struct ClassNode {
    int unk0;
    void* parent;
};

}
Messages::ClassInfo GUI::GoToQuestMessage::s_classInfo;
unsigned int GUI::GoToQuestMessage::GetType::s_guard;

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToQuestMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage>
    QuestHandler;
namespace Messages
{
namespace Private
{
    template <> __forceinline QuestHandler::MemberFunctionMessageHandler()
    {
        *(bool(GUI::DragonAgeGUISystem::**)(const GUI::GoToQuestMessage&))(&handlerFn)
            = &GUI::DragonAgeGUISystem::HandleMessage_GoToQuestMessage;
    }
}
}
// FUNCTION: 0x0060D4F0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToQuestMessage()
{
    void* storage = ::operator new(0x10);
    QuestHandler* h = storage ? new (storage) QuestHandler : 0;
    if ((GoToQuestMessage::GetType::s_guard & 1) == 0) {
        GoToQuestMessage::GetType::s_guard |= 1;
        GoToQuestMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GoToQuestMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D580_GUI_DragonAgeGUISystem_RegisterHandler_GoToCodexMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToCodexMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage>
    Handler_0x0060D580;
template <> inline Handler_0x0060D580::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToCodexMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToCodexMessage;
}

// FUNCTION: 0x0060D580
void GUI::DragonAgeGUISystem::RegisterHandler_GoToCodexMessage()
{
    Handler_0x0060D580* h = new Handler_0x0060D580;
    if ((GUI::GoToCodexMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToCodexMessage::GetType::s_guard |= 1;
        GUI::GoToCodexMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToCodexMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D8E0_GUI_DragonAgeGUISystem_RegisterHandler_GoToForumsMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToForumsMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage>
    Handler_0x0060D8E0;
template <> inline Handler_0x0060D8E0::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToForumsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToForumsMessage;
}

// FUNCTION: 0x0060D8E0
void GUI::DragonAgeGUISystem::RegisterHandler_GoToForumsMessage()
{
    Handler_0x0060D8E0* h = new Handler_0x0060D8E0;
    if ((GUI::GoToForumsMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToForumsMessage::GetType::s_guard |= 1;
        GUI::GoToForumsMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToForumsMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060D970_GUI_DragonAgeGUISystem_RegisterHandler_GoToOnlineProfileMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::GoToOnlineProfileMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage>
    Handler_0x0060D970;
template <> inline Handler_0x0060D970::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::GoToOnlineProfileMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_GoToOnlineProfileMessage;
}

// FUNCTION: 0x0060D970
void GUI::DragonAgeGUISystem::RegisterHandler_GoToOnlineProfileMessage()
{
    Handler_0x0060D970* h = new Handler_0x0060D970;
    if ((GUI::GoToOnlineProfileMessage::GetType::s_guard & 1) == 0) {
        GUI::GoToOnlineProfileMessage::GetType::s_guard |= 1;
        GUI::GoToOnlineProfileMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::GoToOnlineProfileMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0060DC60_GUI_DragonAgeGUISystem_RegisterHandler_TestSoundSetMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, GUI::TestSoundSetMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage>
    Handler_0x0060DC60;
template <> inline Handler_0x0060DC60::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::TestSoundSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage;
}

// FUNCTION: 0x0060DC60
void GUI::DragonAgeGUISystem::RegisterHandler_TestSoundSetMessage()
{
    Handler_0x0060DC60* h = new Handler_0x0060DC60;
    if ((GUI::TestSoundSetMessage::GetType::s_guard & 1) == 0) {
        GUI::TestSoundSetMessage::GetType::s_guard |= 1;
        GUI::TestSoundSetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&GUI::TestSoundSetMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x0060F840_GUI_DragonAgeGUISystem_RegisterHandler_SelectNextCharacterMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, SelectNextCharacterMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage>
    Handler_0x0060F840;
template <> inline Handler_0x0060F840::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const SelectNextCharacterMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage;
}

// FUNCTION: 0x0060F840
void GUI::DragonAgeGUISystem::RegisterHandler_SelectNextCharacterMessage()
{
    Handler_0x0060F840* h = new Handler_0x0060F840;
    if ((SelectNextCharacterMessage::GetType::s_guard & 1) == 0) {
        SelectNextCharacterMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register(
            (unsigned int*)StaticClassInfo(), (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}

// From src/GUI/0x00613820_GUI_DragonAgeGUISystem_RegisterHandler_DisplayLastFullScreenGUIMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, DisplayLastFullScreenGUIMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage>
    Handler_0x00613820;
template <> inline Handler_0x00613820::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const DisplayLastFullScreenGUIMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_DisplayLastFullScreenGUIMessage;
}

extern unsigned DAT_00C331C8;
extern unsigned DAT_00C1D264;

// FUNCTION: 0x00613820
void GUI::DragonAgeGUISystem::RegisterHandler_DisplayLastFullScreenGUIMessage()
{
    Handler_0x00613820* h = new Handler_0x00613820;
    if ((DAT_00C331C8 & 1) == 0) {
        DAT_00C331C8 |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayLastFullScreenGUIMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&DisplayLastFullScreenGUIMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x00613980_GUI_DragonAgeGUISystem_RegisterHandler_CycleFullScreenGUILeftMessage.cpp
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem, CycleFullScreenGUILeftMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage>
    Handler_0x00613980;
template <> inline Handler_0x00613980::MemberFunctionMessageHandler()
{
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUILeftMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUILeftMessage;
}

// FUNCTION: 0x00613980
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUILeftMessage()
{
    Handler_0x00613980* h = new Handler_0x00613980;
    if ((CycleFullScreenGUILeftMessage::GetType::s_guard & 1) == 0) {
        CycleFullScreenGUILeftMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUILeftMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)
        ->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&CycleFullScreenGUILeftMessage::s_classInfo,
            (unsigned int)h);
}

// From src/GUI/0x0060BC60_GUI_DragonAgeGUISystem_OnGameModeChanged.cpp
// FUNCTION: 0x0060BC60
void GUI::DragonAgeGUISystem::OnGameModeChanged()
{
    int gameMode = g_clientExoApp->GetGameMode();
    if (gameMode == 0 || gameMode == 1) {
        ShowHud();
        CCModule* module = g_clientExoApp->GetModule();
        if (module == 0) {
            return;
        }
        if (module->unk498 == 0) {
            return;
        }
        if (module->unk498->unk88 == 0) {
            return;
        }
    } else {
        bool bVar2 = (gameMode == 3 || gameMode == 0xb) && (char)IsFullScreenPanelShown();
        bool bVar1 = gameMode == 3 && dialogBoxUp;
        bool bVar7 = false;
        if (gameMode == 9) {
            GameMode* m = g_clientExoApp->gameModeController->modes[9];
            if (m != 0) {
                bVar7 = m->GetLoadKind() == 3;
            }
        }
        if (!bVar2 && !bVar1 && !bVar7) {
            if (gameMode == 3) {
                HideHud();
            } else {
                CloseHud();
            }
            return;
        }
        g_clientExoApp->guiSystem->ShowScene(0x28);
        g_clientExoApp->guiSystem->ShowScene(0x1c);
        g_clientExoApp->guiSystem->ShowScene(0x2a);
        g_clientExoApp->guiSystem->ShowScene(0x2b);
        g_clientExoApp->guiSystem->ShowScene(0x29);
        g_clientExoApp->guiSystem->HideScene(0x2f);
    }
    g_clientExoApp->guiSystem->HideScene(0x2c);
}

// From src/GUI/0x0060C890_GUI_DragonAgeGUISystem_SelectDefaultCharacter.cpp
// FUNCTION: 0x0060C890
void GUI::DragonAgeGUISystem::SelectDefaultCharacter()
{
    if (followerForGui != 0xffffffff) {
        SetSelectedChar(followerForGui);
        followerForGui = 0xffffffff;
        return;
    }
    g_clientExoApp->GetParty();
    int id;
    if (g_clientExoApp == 0) {
        id = -1;
    } else {
        id = g_clientExoApp->GetControlledCreatureId();
    }
    CCCreature* c = (CCCreature*)g_clientExoApp->GetCreatureById(id);
    if (c != 0 && c->isSummonedCreature.GetByte_0xC()) {
        if (g_clientExoApp->GetGameMode() == 3) {
            int obj = c->GetSummonEffectObject();
            if (obj != -1) {
                id = obj;
            }
        }
    }
    SetSelectedChar(id);
}
