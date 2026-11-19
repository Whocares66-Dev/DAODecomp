// Candidate for 0x005D5AF0 CClientExoApp::GetProjectileById. Check: python tools/daocheck.py <this file>

class CGameObjectArray;
bool GetGameObjectStub(CGameObjectArray* self, unsigned int id, int* out);

class CGameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual int vf20();
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

extern unsigned char DAT_00B59409;
extern unsigned char DAT_00B593FF;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    int GetProjectileById(unsigned int id);
};

// FUNCTION: 0x005D5AF0
int CClientExoApp::GetProjectileById(unsigned int id)
{
    CGameObject* obj = 0;
    bool ok = stubObject->GetGameObject(id, &obj);
    if (ok == DAT_00B59409) {
        if (obj != 0 && *((unsigned char*)obj + 0x14) == DAT_00B593FF) {
            return obj->vf20();
        }
    }
    return 0;
}
