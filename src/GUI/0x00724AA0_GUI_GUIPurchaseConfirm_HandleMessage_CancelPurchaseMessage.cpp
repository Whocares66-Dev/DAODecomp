namespace GUI { class GUISystem; }

struct GUISystemStandIn {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void SetPriority(int p);
};

struct CClientExoApp {
    char pad0[0x158];
    GUISystemStandIn* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ContentManager {
public:
    bool ClearPurchaseList();
};

class OnlineFeatures {
public:
    char pad0[0x6d20];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

namespace GUI {
class GUIScene {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotified(void* message);
    int pad[(0xc0 - 0x80) / 4];
};

class GUIPurchaseConfirm : public GUIScene {
public:
    bool HandleMessage_CancelPurchaseMessage(void* message);
};
}

// FUNCTION: 0x00724AA0
bool GUI::GUIPurchaseConfirm::HandleMessage_CancelPurchaseMessage(void* message)
{
    if (g_clientExoApp != 0) {
        GUISystemStandIn* sys = g_clientExoApp->guiSystem;
        if (sys != 0) {
            sys->SetPriority(0x32);
        }
    }
    if (EclipseGame::Get() != 0) {
        OnlineFeatures* of = EclipseGame::Get()->GetOnlineFeatures();
        if (of->contentManager != 0) {
            of->contentManager->ClearPurchaseList();
        }
    }
    return true;
}
