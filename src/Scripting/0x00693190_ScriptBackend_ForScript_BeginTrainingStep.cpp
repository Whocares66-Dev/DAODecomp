namespace GUI {
    class DragonAgeGUISystem {
    public:
        void SetAllGuiHighlights(bool on);
    };
}

struct CClientExoApp {
    int pad0[0x158 / 4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class CScriptTarget {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
    virtual void vfunc8();
    virtual void vfunc9();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc20();
    virtual void vfunc21(int value);
};

class ScriptBackend {
public:
    int pad0[0x8c / 4];
    CScriptTarget target;
    int unk90[(0x9c - 0x8c - 4) / 4];
    int unk9c;
    int unka0;
    void ForScript_BeginTrainingStep(int a, int b, int c);
};

// FUNCTION: 0x00693190
void ScriptBackend::ForScript_BeginTrainingStep(int a, int b, int c)
{
    unk9c = b;
    unka0 = c;
    target.vfunc21(a);
    GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
    if (gui != 0) {
        gui->SetAllGuiHighlights(false);
    }
}
