class GameObject {
public:
    virtual ~GameObject();
    virtual void vslot1();
    virtual void vslot2();
    virtual GameObject* GetOwner();
    char pad0[0x4a8];
    int unk4AC;
};

class CClientExoApp {
public:
    GameObject* GetObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CGameEffect {
public:
    void SetCreator(int id);
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

// FUNCTION: 0x0079F410
void __cdecl CGameEffect::SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
{
    GameObject* obj = g_clientExoApp->GetObjectById(creatorId);
    if (obj != 0) {
        if (obj->GetOwner() != 0) {
            creatorId = obj->GetOwner()->unk4AC;
        }
    }
    effect->SetCreator(creatorId);
}
