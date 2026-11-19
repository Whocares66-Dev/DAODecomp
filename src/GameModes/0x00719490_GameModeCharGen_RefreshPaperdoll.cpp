namespace GUI {
// keeps its own GUIPaperdoll: C2039 'UpdateCharacterPortrait' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    void UpdateCharacterPortrait();
};

class GUIScreen {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual GUIScreen* GetScreen(int which);
    char pad0[0xbc - 4];
    unsigned char visible;
    char pad1[0x110 - 0xbd];
    GUIPaperdoll* paperdoll;
};

class GUISystem {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual GUIScreen* GetScreen(int which);
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::GUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class GameModeCharGen {
public:
    static void RefreshPaperdoll();
};

// FUNCTION: 0x00719490
void GameModeCharGen::RefreshPaperdoll()
{
    GUI::GUISystem* sys = g_clientExoApp->guiSystem;
    if (sys != 0) {
        GUI::GUIScreen* screen = sys->GetScreen(1);
        if (screen != 0 && screen->visible != 0) {
            screen->paperdoll->UpdateCharacterPortrait();
        }
    }
}
