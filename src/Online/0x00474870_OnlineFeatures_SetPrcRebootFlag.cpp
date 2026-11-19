// Candidate for 0x00474870 OnlineFeatures::SetPrcRebootFlag.

class GuiSystem {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void vfunc38(int code);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void SetPrcRebootFlag(unsigned char connecting);
private:
    char pad0[0xED];
    unsigned char unkED;
};

// FUNCTION: 0x00474870
void OnlineFeatures::SetPrcRebootFlag(unsigned char connecting)
{
    if (connecting == 0 && g_clientExoApp != 0) {
        GuiSystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->vfunc38(0x31);
        }
    }
    unkED = connecting;
}
