// Candidate for 0x004749B0 OnlineFeatures::OnAccountCreated.

namespace GUI {
class GUILogin {
public:
    void StoreAccountCreationDetails();
};
}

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
    virtual void vfunc3C();
    virtual void vfunc40();
    virtual void vfunc44();
    virtual void vfunc48();
    virtual void vfunc4C();
    virtual void vfunc50();
    virtual void vfunc54();
    virtual void vfunc58();
    virtual void vfunc5C();
    virtual GUI::GUILogin* vfunc60(int code);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void OnAccountCreated(int a);
};

// FUNCTION: 0x004749B0
void OnlineFeatures::OnAccountCreated(int a)
{
    if (g_clientExoApp != 0) {
        GuiSystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0) {
            gui->vfunc38(0x31);
            GUI::GUILogin* login = g_clientExoApp->guiSystem->vfunc60(0x27);
            if (login != 0) {
                login->StoreAccountCreationDetails();
            }
        }
    }
}
