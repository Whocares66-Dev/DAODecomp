// Candidate for 0x005D5C60 CClientExoApp::GetWayPointById.

class GameObject {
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
    virtual int vfunc12();
};

class CGameObjectArray {
public:
    char GetGameObject(int id, GameObject** out);
};

extern char DAT_00B59409;

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0xC8];
    void* stubObject;

    int GetWayPointById(int id);
};

// FUNCTION: 0x005D5C60
int CClientExoApp::GetWayPointById(int id)
{
    GameObject* obj = 0;
    char r = ((CGameObjectArray*)stubObject)->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0) {
        return obj->vfunc12();
    }
    return 0;
}
