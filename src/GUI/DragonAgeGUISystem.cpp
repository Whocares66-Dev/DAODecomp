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
#pragma warning(disable: 4716)

template<> bool std::vector<unsigned int>::empty() const;

template<> void std::vector<unsigned int>::push_back(const unsigned int& value);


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
        ach->SetAchievement(*(const ECBase::ECString*)a, *(const ECBase::ECString*)b, *(const ECBase::ECString*)icon, d);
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
    if (((GUIScene*)Scene(0))->shown == false &&
        ((GUIScene*)Scene(0x2e))->shown == false &&
        ((GUIScene*)Scene(8))->shown == false &&
        ((GUIScene*)Scene(9))->shown == false &&
        ((GUIScene*)Scene(10))->shown == false &&
        ((GUIScene*)Scene(0xd))->shown == false &&
        ((GUIScene*)Scene(0xf))->shown == false &&
        ((GUIScene*)Scene(0x10))->shown == false &&
        ((GUIScene*)Scene(0x16))->shown == false &&
        ((GUIScene*)Scene(0x17))->shown == false &&
        ((GUIScene*)Scene(0x20))->shown == false &&
        ((GUIScene*)Scene(0x26))->shown == false) return 0;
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
float* GUI::DragonAgeGUISystem::ClampToMapRadius(float* out, float x, float y, float cx, float cy, float radius, bool* inside)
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
    : GUISystem(), attr138(0), attr148(false), selectedChar(0u), attr16c(ECBase::ECString()),
      attr194(false), attr1a4(0), attr1b4(ECBase::ECDynArray<HighlightInfo*>(0)),
      fullScreenRing(0u), fullScreens(0u),
      str1fc(), str218(), attr238(false), attr248(0u), attr258(0), attr268(false)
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
