class CCModule;

class CGameObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual CCModule* GetModule();
};

class CGameObjectArray {
public:
    void GetGameObject(unsigned int id, CGameObject** out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    char pad1[0x2b8 - 0xd0];
    unsigned int moduleId;

    CCModule* GetModule();
};

// FUNCTION: 0x005D4FC0
CCModule* CClientExoApp::GetModule()
{
    CGameObject* obj = 0;
    if (stubObject) {
        stubObject->GetGameObject(moduleId, &obj);
        if (obj != 0) {
            return obj->GetModule();
        }
    }
    return 0;
}
