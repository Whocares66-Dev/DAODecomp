class GameObject {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void* GetHandle();
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CameraControllerBase {
public:
    static void* __stdcall FindCreature(unsigned int id);
};

// FUNCTION: 0x007EE810
void* __stdcall CameraControllerBase::FindCreature(unsigned int id) {
    GameObject* obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0) {
        return obj->GetHandle();
    }
    return 0;
}
