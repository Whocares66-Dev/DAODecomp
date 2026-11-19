// Candidate for 0x005D5A00 CClientExoApp::GetMapObjectById. Check: python tools/daocheck.py <this file>

extern char DAT_00B59408;
extern char DAT_00B59409;

class GameObjectStub {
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
    virtual void* vf48();
    char pad0[0x14 - 0x04];
    unsigned char typeByte;
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    void* GetMapObjectById(unsigned int id);
};

// FUNCTION: 0x005D5A00
void* CClientExoApp::GetMapObjectById(unsigned int id)
{
    GameObjectStub* obj = 0;
    char r = (char)stubObject->GetGameObject(id, (int*)&obj);
    if (r == DAT_00B59409) {
        if (obj != 0) {
            if (obj->typeByte == (unsigned char)DAT_00B59408) {
                return obj->vf48();
            }
        }
    }
    return 0;
}
