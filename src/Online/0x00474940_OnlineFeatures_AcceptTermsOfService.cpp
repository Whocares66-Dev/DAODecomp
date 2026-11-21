// Candidate for 0x00474940 OnlineFeatures::AcceptTermsOfService.

void* FUN_0041E260();

namespace GUI {
class GUILogin {
public:
    void HandleLoginState(int status);
};
}

class GuiSystem {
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
    virtual void vf44(bool accepted);
    virtual void* vf48();
    virtual void* vf4C();
    virtual void* vf50();
    virtual void* vf54();
    virtual void* vf58();
    virtual void* vf5C();
    virtual GUI::GUILogin* GetLogin(int id);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void AcceptTermsOfService(bool termsAccepted);
private:
    char pad0[0xDC];
    unsigned char unkDC;
};

// FUNCTION: 0x00474940
void OnlineFeatures::AcceptTermsOfService(bool termsAccepted)
{
    if (unkDC == 0) {
        if (g_clientExoApp != 0) {
            GuiSystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0) {
                GUI::GUILogin* login = gui->GetLogin(0x27);
                if (login != 0) {
                    login->HandleLoginState(7);
                    return;
                }
            }
        }
    } else {
        if (FUN_0041E260() != 0) {
            GuiSystem* gui = (GuiSystem*)FUN_0041E260();
            return gui->vf44(termsAccepted);
        }
    }
}
