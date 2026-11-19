namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual ~DragonAgeGUISystem();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void vfunc7();
};
}

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;

    void DestroyGUISystem();
};

// FUNCTION: 0x005D4500
void CClientExoApp::DestroyGUISystem()
{
    if (guiSystem != 0) {
        guiSystem->vfunc7();
        if (guiSystem != 0) {
            delete guiSystem;
        }
        guiSystem = 0;
    }
}
