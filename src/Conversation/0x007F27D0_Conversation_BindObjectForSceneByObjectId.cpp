class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void * Slot6();
};

class CClientExoApp {
public:
    GameObject * GetGameObjectById(int id);
};

extern CClientExoApp * g_clientExoApp;

class Conversation {
public:
    static void BindObjectForScene(unsigned int obj);
    static void BindObjectForSceneByObjectId(unsigned int objectId);
};

// FUNCTION: 0x007F27D0
void Conversation::BindObjectForSceneByObjectId(unsigned int objectId)
{
    GameObject * obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        void * r = obj->Slot6();
        if (r != 0) {
            objectId = (unsigned int)r;
            BindObjectForScene(objectId);
        }
    }
}
