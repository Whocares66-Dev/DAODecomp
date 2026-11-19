// Candidate for 0x005D5C20 CClientExoApp::GetItemPossessorById. Check: python tools/daocheck.py <this file>

class CGameObject {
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
    virtual void* GetPossessor();
};

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, CGameObject** out);
};

extern char DAT_00B59409;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    void* GetItemPossessorById(unsigned int id);
};

// FUNCTION: 0x005D5C20
void* CClientExoApp::GetItemPossessorById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0) {
        return obj->GetPossessor();
    }
    return 0;
}
