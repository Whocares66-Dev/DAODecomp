namespace GUI {
class DragonAgeGUISystem {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5(void* p);
    virtual bool vfunc6();
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class ClientOptions {
public:
    char pad0[0x118];
    Stub unk118;
};

extern ClientOptions* g_ClientOptions;

class CClientExoApp {
public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem* guiSystem;

    void SetGUISystem(GUI::DragonAgeGUISystem* sys);
};

// FUNCTION: 0x005D4F20
void CClientExoApp::SetGUISystem(GUI::DragonAgeGUISystem* sys)
{
    guiSystem = sys;
    sys->vfunc5(g_ClientOptions->unk118.GetAddress_0xC());
}
