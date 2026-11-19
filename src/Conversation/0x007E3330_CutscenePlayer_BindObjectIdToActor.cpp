class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* GetBoundObject();
};

class CClientExoApp {
public:
    GameObject* GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CutscenePlayer {
public:
    char pad0[0x18];
    bool ended;

    bool BindObjectToActor(int actorId, void* object, bool putBack);
    bool BindObjectIdToActor(int actorId, int objectId, bool putBack);
};

// FUNCTION: 0x007E3330
bool CutscenePlayer::BindObjectIdToActor(int actorId, int objectId, bool putBack)
{
    if (g_clientExoApp != 0 && objectId != -1) {
        GameObject* obj = g_clientExoApp->GetGameObjectById(objectId);
        if (obj != 0) {
            void* object = obj->GetBoundObject();
            if (object != 0) {
                return BindObjectToActor(actorId, object, putBack);
            }
        }
        return false;
    }
    return BindObjectToActor(actorId, 0, false);
}
