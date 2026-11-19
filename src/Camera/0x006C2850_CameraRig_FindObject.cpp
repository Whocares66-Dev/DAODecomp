class GameObject {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CameraRig {
public:
    void* FindObject(unsigned int objectId);
};

// FUNCTION: 0x006C2850
void* CameraRig::FindObject(unsigned int objectId)
{
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        if (obj->Slot6() != 0) {
            return obj->Slot6();
        }
    }
    return 0;
}
