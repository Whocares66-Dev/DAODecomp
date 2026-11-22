#define STDWSTRING_GS_BUFFER
#include <PopupData.h>
namespace std {
    template<class T> class vector { public:
        int p[4];
        void push_back(const T&);
    };
}
namespace SmartData {
    template<class T> class Attribute { public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void f14();
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void SetValue(T);
    };
}
class Stub { public:
    int pad[4];
    bool GetByte_0xC();
};
class OnlineFeatures { public:
    char pad[0xcc];
    Stub flag;
    char pad2[0x11];
    bool unkED;
    char pad3[0x2e];
    std::vector<unsigned> scenes;
};
class EclipseGame { public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};
class Notifications { public:
    int pad;
    void AddConnectionLostAlert();
};
class CCParty { public:
    char pad[0x330];
    Notifications notifications;
};
class GameModeController { public:
    char pad[0x78];
    int mode;
};
namespace GUI {
    class GUIScene { public:
        char pad[0xbc];
        bool active;
    };
    class DragonAgeGUISystem { public:
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
        virtual void f5();
        virtual void f6();
        virtual void f7();
        virtual void f8();
        virtual void f9();
        virtual void f10();
        virtual void f11();
        virtual void f12();
        virtual void f13();
        virtual void CloseScene(int);
        virtual void f15();
        virtual void f16();
        virtual void f17();
        virtual void f18();
        virtual void f19();
        virtual void f20();
        virtual void f21();
        virtual void f22();
        virtual void f23();
        virtual GUIScene* Scene(int);
        void HideAndUnstack(int);
        bool ShowPopup(void*);
    };
    class GUILogin { public:
        char pad0[0xc0];
        SmartData::Attribute<std::wstring*> s0c0;
        char pad1[0x24];
        SmartData::Attribute<std::wstring*> sE8;
        char pad2[0x16c];
        SmartData::Attribute<int> b258;
        char pad3[0xc];
        SmartData::Attribute<int> b268;
        char pad4[0x2c];
        SmartData::Attribute<int> i298;
        char pad5[0x6c];
        bool flag308,flag309;
        bool HandleLoginState(int status);
    };
}
class CClientExoApp { public:
    char pad[0x114];
    GameModeController* gameModeController;
    char pad2[0x40];
    GUI::DragonAgeGUISystem* guiSystem;
    CCParty* GetParty();
};
extern CClientExoApp* g_clientExoApp;
namespace ECBase {
    class ECString { public:
        ECString* Assign(const wchar_t*);
    };
}
// FUNCTION: 0x0061CEB0
bool GUI::GUILogin::HandleLoginState(int status) {
    if (!g_clientExoApp) return true;
    DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (!gui) return true;
    switch(status) {
        case 1:
        if (!EclipseGame::Get()->GetOnlineFeatures()->unkED) gui->CloseScene(0x31);
        if (!flag308) {
            gui->HideAndUnstack(0x27);
            s0c0.SetValue(LocString(0x5b689).GetText());
            sE8.SetValue(LocString(0x5faa1).GetText());
            i298.SetValue(0);
        } else {
            gui->HideAndUnstack(0x33);
            s0c0.SetValue(LocString(0x5b689).GetText());
            sE8.SetValue(LocString(0x5b68c).GetText());
            i298.SetValue(0);
            unsigned scene=0x27;
            OnlineFeatures* features=EclipseGame::Get()->GetOnlineFeatures();
            features->scenes.push_back(scene);
        }
        flag308=false;
        flag309=false;
        b258.SetValue(0);
        b268.SetValue(0);
        break;
        case 5:
        if (!EclipseGame::Get()) break;
        gui->CloseScene(0x31);
        s0c0.SetValue(LocString(0x5b68d).GetText());
        sE8.SetValue(LocString(0x5b68e).GetText());
        i298.SetValue(1);
        gui=g_clientExoApp->guiSystem;
        { GUIScene* scene;
            GameModeController* mode;
            if (gui && (scene=gui->Scene(0x27)) && !scene->active && g_clientExoApp && (mode=g_clientExoApp->gameModeController) && mode->mode==8  ) {
                OnlineFeatures* features = EclipseGame::Get()->GetOnlineFeatures();
                if (features->flag.GetByte_0xC()) {
                    PopupData popup;
                    popup.first.AssignText((const wchar_t*)LocString(0x5b68e).GetText());
                    *(bool*)&popup.pad138 = false;
                    popup.locs28[0].SetStringId(0x4f76b);
                    ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUILogin.ErrorResult");
                    gui->ShowPopup(&popup);
                }
            }
        }
        if (g_clientExoApp->GetParty()) { CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
        case 6:
        if (!EclipseGame::Get()) break;
        gui->CloseScene(0x31);
        s0c0.SetValue(LocString(0x5b68f).GetText());
        sE8.SetValue(LocString(0x5b690).GetText());
        i298.SetValue(1);
        alert:
        if (g_clientExoApp->GetParty()) { CCParty* party = g_clientExoApp->GetParty();
            party->notifications.AddConnectionLostAlert();
        }
        break;
        case 7: {
            gui->CloseScene(0x31);
            gui->HideAndUnstack(0x33);
            flag308=false;
            flag309=false;
            b258.SetValue(0);
            b268.SetValue(0);
            std::wstring text(*LocString(0x5b68e).GetText());
            PopupData popup;
            popup.first.AssignText((const wchar_t*)&text);
            *(bool*)&popup.pad138 = false;
            popup.locs28[0].SetStringId(0x4f76b);
            ((ECBase::ECString*)&popup.slots[0])->Assign(L"GUI.DialogBoxClosed");
            gui->ShowPopup(&popup);
            break;
        }
    }
    return true;
}
