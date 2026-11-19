// Candidate for 0x005D5910 CClientExoApp::GetModuleById.

extern char DAT_00b59409;
extern char DAT_00b593fa;

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, int* out);
};

class CGameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual unsigned int vf7();
    char pad0[0x14 - 0x04];
    char objType;
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    unsigned int GetModuleById(unsigned int id);
};

// FUNCTION: 0x005D5910
unsigned int CClientExoApp::GetModuleById(unsigned int id)
{
    CGameObject* obj = 0;
    char r = stubObject->GetGameObject(id, (int*)&obj);
    if (r == DAT_00b59409) {
        if (obj != 0 && obj->objType == DAT_00b593fa) {
            return obj->vf7();
        }
    }
    return 0;
}
