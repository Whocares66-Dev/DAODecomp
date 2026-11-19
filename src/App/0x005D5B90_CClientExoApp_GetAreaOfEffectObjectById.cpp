// Candidate for 0x005D5B90 CClientExoApp::GetAreaOfEffectObjectById. Check: python tools/daocheck.py <this file>

class CGameObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual int vfunc3();
    char pad0[0x14 - 0x04];
    unsigned char type;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

extern bool DAT_00B59409;
extern unsigned char DAT_00B59401;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    int GetAreaOfEffectObjectById(unsigned int id);
};

// FUNCTION: 0x005D5B90
int CClientExoApp::GetAreaOfEffectObjectById(unsigned int id)
{
    CGameObject* obj = 0;
    bool r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0 && obj->type == DAT_00B59401) {
        return obj->vfunc3();
    }
    return 0;
}
