#include <windows.h>

namespace GUI {
class GUIBookback;
}

class GUISystem {
public:
    virtual void* vf00();
    virtual void* vf04();
    virtual void* vf08();
    virtual void* vf0C();
    virtual void* vf10();
    virtual void* vf14();
    virtual void* vf18();
    virtual void* vf1C();
    virtual void* vf20();
    virtual void* vf24();
    virtual void* vf28();
    virtual void* vf2C();
    virtual void* vf30();
    virtual void* vf34();
    virtual void* vf38();
    virtual void* vf3C();
    virtual void* vf40();
    virtual void* vf44();
    virtual void* vf48();
    virtual void* vf4C();
    virtual void* vf50();
    virtual void* vf54();
    virtual void* vf58();
    virtual void* vf5C();
    virtual void* vf60(int id);
};

namespace GUI {
class GUIBookback {
public:
    void SetShowBlack(bool show);
};
}

class WorldMap {
public:
    int GetTravelState();
};

class Inner {
public:
    char pad0[0x95];
    unsigned char flag95;
};

class Obj58 {
public:
    char pad0[0xc];
    Inner* inner;
};

class Holder114 {
public:
    char pad0[0x58];
    Obj58* obj58;
};

class CClientExoApp {
public:
    char pad0[0x114];
    Holder114* holder114;
    char pad1[0x158 - 0x118];
    GUISystem* guiSystem;

    WorldMap* GetWorldMap();
};

extern CClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    char pad0[0x8c];
    void SetScreen(int screen);
    bool UseWorldMapAsScreen();
};

// FUNCTION: 0x006C6060
bool GameModeLoading::UseWorldMapAsScreen()
{
    GUISystem* gui = g_clientExoApp->guiSystem;
    char* p = (char*)gui->vf60(0x10);
    if (p[0xbc] != 0) {
        WorldMap* wm = g_clientExoApp->GetWorldMap();
        if (wm->GetTravelState() != 0) {
            g_clientExoApp->holder114->obj58->inner->flag95 = 0;
            SetScreen(0x10);
            GUI::GUIBookback* bb = (GUI::GUIBookback*)g_clientExoApp->guiSystem->vf60(0x3b);
            if (bb != 0) {
                bb->SetShowBlack(true);
            }
            return true;
        }
    }
    return false;
}
