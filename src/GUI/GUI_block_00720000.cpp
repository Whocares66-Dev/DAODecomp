#include "GUI/DragonAgeGUISystem.h"
#include "CClientExoApp.h"
#include "ECBase/ECString.h"
#include "ContentManager.h"
#include "EclipseGame.h"

namespace GUI {


class SubObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21(int arg);
};

class GUIItemExamine {
public:
    bool HandleMessage_ShowItemExamineMessage(int param_1);
    int pad0[0xc0 / 4];
    SubObject sub0xC0;
    int pad1[(0xe8 - 0xc4) / 4];
    SubObject sub0xE8;
    int pad2[(0xf8 - 0xec) / 4];
    SubObject sub0xF8;
};

}


extern CClientExoApp* g_clientExoApp;

namespace ECResMan {
class ResMan {
public:
    void AddSource(const ECBase::ECString& name, bool flag, int id, int a, void* p, int b, int c);
};
ResMan* Manager();
}

namespace SmartData {
class RefreshHolder {
public:
    virtual void unk00(); virtual void unk04(); virtual void unk08(); virtual void unk0C();
    virtual void unk10(); virtual void unk14(); virtual void unk18(); virtual void unk1C();
    virtual void unk20(); virtual void unk24(); virtual void unk28(); virtual void unk2C();
    virtual void unk30(); virtual void unk34(); virtual void unk38(); virtual void unk3C();
    virtual void unk40(); virtual void unk44(); virtual void unk48(); virtual void unk4C();
    virtual void RefreshData();
};
}

namespace GUI {
class GUIScene {
public:
    void OnShow();
    int pad0[7];   // 0x00..0x1B
};

class GUIScreenshots : public GUI::GUIScene {
public:
    void OnShow();
    SmartData::RefreshHolder holder;   // 0x1C
};
}

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};



namespace GUI {
class GUIContentManager {
public:
    void RefreshData();
};
}

// From src/GUI/0x00720010_GUI_GUIItemExamine_HandleMessage_ShowItemExamineMessage.cpp
// FUNCTION: 0x00720010
bool GUI::GUIItemExamine::HandleMessage_ShowItemExamineMessage(int param_1)
{
    sub0xC0.Slot21(param_1 + 4);
    sub0xE8.Slot21((unsigned char)*(unsigned char*)(param_1 + 0x20));
    sub0xF8.Slot21((unsigned char)*(unsigned char*)(param_1 + 0x21));
    GUI::DragonAgeGUISystem* gs = (GUI::DragonAgeGUISystem *)(g_clientExoApp->guiSystem);
    if (gs != 0) {
        gs->ShowAndPushScene(0x3a);
    }
    return true;
}

// From src/GUI/0x00720790_GUI_GUIScreenshots_OnShow.cpp
// FUNCTION: 0x00720790
void GUI::GUIScreenshots::OnShow()
{
    ECResMan::Manager()->AddSource(L"SCREENSHOTS:", false, 0x186a5, 0, 0, 0, 0);
    holder.RefreshData();
    GUIScene::OnShow();
}

// From src/GUI/0x00723590_GUI_GUIContentManager_RefreshData.cpp
// FUNCTION: 0x00723590
void GUI::GUIContentManager::RefreshData()
{
    if (EclipseGame::Get() != 0) {
        EclipseGame* game = EclipseGame::Get();
        OnlineFeatures* online = game->GetOnlineFeatures();
        ContentManager* cm = online->contentManager;
        if (cm != 0) {
            cm->Refresh(1, 1);
        }
    }
}
