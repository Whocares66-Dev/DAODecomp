// Candidate for 0x0069D2E0 CCPlayer::GetControlledCreature.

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

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp* g_clientExoApp;

class CCreature;

class CCPlayer {
public:
    char pad0[0x5C];
    unsigned int controlledId;
    CCreature* GetControlledCreature();
};

// FUNCTION: 0x0069D2E0
CCreature* CCPlayer::GetControlledCreature()
{
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(controlledId);
    if (obj != 0) {
        if (obj->Slot6() != 0) {
            return (CCreature*)obj->Slot6();
        }
    }
    return 0;
}
