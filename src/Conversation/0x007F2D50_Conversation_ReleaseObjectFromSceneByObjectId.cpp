class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class GameObject {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual int IsSceneReleasable();
};

class Conversation {
public:
    static void ReleaseObjectFromScene(int object);
    static void ReleaseObjectFromSceneByObjectId(int objectId);
};

// FUNCTION: 0x007F2D50
void Conversation::ReleaseObjectFromSceneByObjectId(int objectId)
{
    GameObject* obj = reinterpret_cast<GameObject*>(g_clientExoApp->GetGameObjectById(objectId));
    if (obj != 0) {
        int r = obj->IsSceneReleasable();
        if (r != 0) {
            ReleaseObjectFromScene(r);
            return;
        }
    }
}
