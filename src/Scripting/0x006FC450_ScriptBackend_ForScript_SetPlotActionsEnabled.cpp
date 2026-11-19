struct Stub {
    void* GetAddress_0xC();
};

class PlotActionsObject {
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
};

class ScriptBackend {
public:
    int pad0[0x94 / 4];
    PlotActionsObject plotActions;
    void ForScript_SetPlotActionsEnabled(unsigned char enabled);
};

// FUNCTION: 0x006FC450
void ScriptBackend::ForScript_SetPlotActionsEnabled(unsigned char enabled)
{
    unsigned char* p = (unsigned char*)((Stub*)&plotActions)->GetAddress_0xC();
    *p = enabled;
    plotActions.vfunc9();
}
