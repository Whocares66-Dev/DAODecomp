// Candidate for 0x00474C20 OnlineFeatures::CanShowOnlineScreen.

class GameModeController {
public:
    char pad0[0x78];
    int currentMode;
};

class GuiObject {
public:
    char pad0[0xBC];
    unsigned char flagBC;
};

class GuiSystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GuiObject* GetObject(int id);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x158 - 0x118];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    static bool __stdcall CanShowOnlineScreen(int scene);
};

// FUNCTION: 0x00474C20
bool __stdcall OnlineFeatures::CanShowOnlineScreen(int scene)
{
    if (g_clientExoApp != 0) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        if (gmc != 0) {
            int mode = gmc->currentMode;
            switch (scene) {
            case 0x27:
            case 0x32:
            case 0x33:
            case 0x35:
                if (mode == 1 || mode == 2 || mode == 4 || mode == 5 || mode == 9 || mode == 10) {
                    return false;
                }
                break;
            case 0x37:
                if (mode == 4) return false;
                if (mode == 5) return false;
                if (mode == 9) return false;
                if (mode == 10) return false;
                if (mode == 3) return false;
                {
                    GuiSystem* gs = g_clientExoApp->guiSystem;
                    if (gs != 0) {
                        GuiObject* o = gs->GetObject(0x37);
                        if (o != 0 && o->flagBC != 0) {
                            return false;
                        }
                    }
                }
                break;
            }
        }
    }
    return true;
}
