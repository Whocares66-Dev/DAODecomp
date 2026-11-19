class AIEvent;
class GameObject;
class CCArea;
class CCModule;

class AIEvent {
public:
    virtual void Release(int freeMemory);
    int unk4;
    int unk8;
    int unkC;
    int objectId;
    int type;
    void** data;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCArea {
public:
    void EventHandler(int type, int a2, void** p, int a4, int a5);
};

class CCModule {
public:
    void EventHandler(int type, int a2, void** p, int a4, int a5);
};

class GameObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual CCArea* vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual GameObject* vf18();
    virtual CCModule* vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual void vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vf0c8(int type, int a2, void** p, int a4, int a5);
    char pad0[0x10];
    unsigned char kind;
};

class AIMaster {
public:
    void ProcessEvent(AIEvent** ev);
    void DeleteEventData(int type, void* data);
};

// FUNCTION: 0x0064A8C0
void AIMaster::ProcessEvent(AIEvent** ev)
{
    AIEvent* e = *ev;
    if (e == 0) {
        return;
    }
    int a4 = e->unk4;
    int a2 = e->unk8;
    int y = e->unkC;
    int type = e->type;
    int objectId = e->objectId;
    void** p = e->data;
    e->Release(1);
    *ev = 0;
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        if (obj->vf18() != 0) {
            GameObject* h = obj->vf18();
            if (h == 0) {
                return;
            }
            h->vf0c8(type, y, p, a4, a2);
            return;
        }
        if (obj->kind == 4) {
            obj->vf08()->EventHandler(type, y, p, a4, a2);
            return;
        }
        if (obj->kind == 3) {
            obj->vf1c()->EventHandler(type, y, p, a4, a2);
            return;
        }
    }
    if (p != 0) {
        DeleteEventData(type, p);
    }
}
