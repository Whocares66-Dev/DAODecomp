// Candidate for 0x005D5BE0 CClientExoApp::GetObjectById.

class GameObject {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual int vfunc6();
};

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, GameObject** out);
};

extern unsigned char DAT_00B59409;

class CClientExoApp {
public:
    int pad0[0xcc / 4];
    CGameObjectArray* stubObject;

    int GetObjectById(unsigned int id);
};

// FUNCTION: 0x005D5BE0
int CClientExoApp::GetObjectById(unsigned int id)
{
    GameObject* obj = 0;
    unsigned char r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409 && obj != 0) {
        return obj->vfunc6();
    }
    return 0;
}
