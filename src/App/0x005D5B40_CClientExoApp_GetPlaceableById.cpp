// Candidate for 0x005D5B40 CClientExoApp::GetPlaceableById.

extern char DAT_00B59409;
extern char DAT_00B59400;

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
    virtual int vf24();
};

class CGameObjectArray {
public:
    char GetGameObject(unsigned int id, GameObject** out);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;

    int GetPlaceableById(unsigned int id);
};

// FUNCTION: 0x005D5B40
int CClientExoApp::GetPlaceableById(unsigned int id)
{
    GameObject* obj = 0;
    char r = stubObject->GetGameObject(id, &obj);
    if (r == DAT_00B59409) {
        if (obj != 0) {
            if (*((char*)obj + 0x14) == DAT_00B59400) {
                return obj->vf24();
            }
        }
    }
    return 0;
}
