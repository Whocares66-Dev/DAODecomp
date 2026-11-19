class Stub {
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
    unsigned int* GetAddress_0xC();
};

class ArmyInfo {
public:
    int pad0[0x7c / 4];
    Stub unk7c;
};

class ArmyControl {
public:
    static ArmyInfo* __stdcall FindArmyInfoById(unsigned int id);
};

class ScriptBackend {
public:
    void ForScript_SetPlotActionCount(unsigned int id, unsigned int count);
};

// FUNCTION: 0x006FD050
void ScriptBackend::ForScript_SetPlotActionCount(unsigned int id, unsigned int count)
{
    ArmyInfo* info = ArmyControl::FindArmyInfoById(id);
    if (info) {
        unsigned int* p = info->unk7c.GetAddress_0xC();
        *p = count;
        info->unk7c.vfunc9();
    }
}
