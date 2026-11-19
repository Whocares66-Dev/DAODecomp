// Candidate for 0x005D5A50 CClientExoApp::GetMapLocationById.

extern unsigned char DAT_00B59409;
extern unsigned char DAT_00B59406;

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void* GetMapLocation();
    char pad0[0x14 - 4];
    unsigned char kind;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    void* GetMapLocationById(unsigned int id);
};

// FUNCTION: 0x005D5A50
void* CClientExoApp::GetMapLocationById(unsigned int id)
{
    GameObject* obj = 0;
    bool ok = stubObject->GetGameObject(id, (int*)&obj);
    if (ok == DAT_00B59409) {
        if (obj != 0) {
            if (obj->kind == DAT_00B59406) {
                return obj->GetMapLocation();
            }
        }
    }
    return 0;
}
