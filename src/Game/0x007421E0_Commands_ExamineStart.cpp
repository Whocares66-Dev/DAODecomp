class CommandObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
};

class Commands {
public:
    int ExamineStart(void* command, void* object);
};

// FUNCTION: 0x007421E0
int Commands::ExamineStart(void* command, void* object)
{
    ((CommandObject*)object)->Slot4();
    return 1;
}
