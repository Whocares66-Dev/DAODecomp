class CCCreature {
public:
    void DropWalk();
};

class CommandObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual CCCreature* GetCreature();
};

class Commands {
public:
    char pad0[0x50];
    int unk50;
    int EndShared(void* command, void* object);
    int MoveToObjectEnd(void* command, void* object);
};

// FUNCTION: 0x00746DD0
int Commands::MoveToObjectEnd(void* command, void* object)
{
    CCCreature* creature = ((CommandObject*)object)->GetCreature();
    if (creature != 0 && unk50 != 1) {
        creature->DropWalk();
    }
    return EndShared(command, object);
}
