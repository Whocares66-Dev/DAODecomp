class CommandTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Slot2(void* a, void* b);
};

class Commands {
public:
    char pad0[0x2c];
    CommandTarget* target;

    int Start(void* a, void* b);
};

// FUNCTION: 0x00990A90
int Commands::Start(void* a, void* b)
{
    return target->Slot2(a, b);
}
