// Candidate for 0x00747330 Commands::FlyEnd.

class CCCreature {
public:
    void EnableControllerCollision();
};

class FlyObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CCCreature* GetCreature();
};

class Commands {
public:
    int EndShared(void* command, void* object);
    int FlyEnd(void* command, void* object);
};

// FUNCTION: 0x00747330
int Commands::FlyEnd(void* command, void* object)
{
    FlyObject* obj = (FlyObject*)object;
    CCCreature* c = obj->GetCreature();
    if (c != 0) {
        c->EnableControllerCollision();
    }
    return EndShared(command, object);
}
