// Candidate for 0x00A55820 GUI::GUIScene::OnShow.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class Graphics {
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
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38(int flag);
};

extern Graphics* g_graphics;

namespace GUI {

class GUISystem {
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
    virtual void Slot13(int arg);
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void OpenScreen(void* name);
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25(int arg);
};

class GUIManager {
public:
    static GUIManager* Get();
    void PlayGUISound(int row, std::wstring* column);
};

}

namespace SmartData {
class SmartObject {
public:
    virtual ~SmartObject();
    char pad0[0x58 - 4];
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;
extern int __security_cookie;

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    std::wstring name;
    int filename[10];
    int layer;
    unsigned int behaviourMask;
    unsigned int movieFlags;
    int cached[4];
    GUI::GUISystem* system;
    bool shown;
    bool hiddenKept;
    char field_0xBE;
    char field_0xBF;
};
}

// FUNCTION: 0x00A55820
void GUI::GUIScene::OnShow()
{
    if (name.pad[5] != 0) {
        if ((behaviourMask & 1) != 0) {
            g_graphics->Slot38(0);
        }
        system->OpenScreen(&name);
        if ((behaviourMask & 2) != 0) {
            std::wstring wStack_28(L"Click");
            GUIManager::Get()->PlayGUISound(2, &wStack_28);
        }
        shown = true;
        hiddenKept = false;
        if ((behaviourMask & 8) != 0) {
            g_clientExoApp->guiSystem->Slot25(1);
            g_clientExoApp->guiSystem->Slot13(0x3b);
        }
    }
}
