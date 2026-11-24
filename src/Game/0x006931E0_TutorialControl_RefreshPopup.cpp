#include "ECBase/ECString.h"
// Candidate for 0x006931E0 TutorialControl::RefreshPopup.



class GuiSystem {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void CallRefresh(int id, const ECBase::ECString& layer, const ECBase::ECString& arg);
};

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class TutorialControl {
public:
    void RefreshPopup();
};

// FUNCTION: 0x006931E0
void TutorialControl::RefreshPopup()
{
    GuiSystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->CallRefresh(0x1e, L"PopupLayer.RefreshTrainingTutorial", L"");
    }
}
