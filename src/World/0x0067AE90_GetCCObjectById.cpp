// Candidate for 0x0067AE90 GetCCObjectById.

class CGameObjectArray {
public:
    void GetGameObject(unsigned int objectId, void** out);
};

class GameObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void* Slot6();
};

class ClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* gameObjectArray;
};

extern ClientExoApp* g_clientExoApp;

// FUNCTION: 0x0067AE90
void* __stdcall GetCCObjectById(unsigned int objectId)
{
    g_clientExoApp->gameObjectArray->GetGameObject(objectId, (void**)&objectId);
    if (objectId != 0) {
        return ((GameObject*)objectId)->Slot6();
    }
    return 0;
}
