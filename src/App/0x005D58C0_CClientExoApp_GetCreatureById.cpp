class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, int* out);
};

class GameObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4();
    unsigned char pad0[0x10];
    unsigned char type;
};

extern unsigned char DAT_00B59409;
extern unsigned char DAT_00B593FC;

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    int GetCreatureById(unsigned int id);
};

// FUNCTION: 0x005D58C0
int CClientExoApp::GetCreatureById(unsigned int id)
{
    GameObject* obj = 0;
    bool r = stubObject->GetGameObject(id, (int*)&obj);
    if (r == DAT_00B59409 && obj != 0 && obj->type == DAT_00B593FC) {
        return obj->vf4();
    }
    return 0;
}
