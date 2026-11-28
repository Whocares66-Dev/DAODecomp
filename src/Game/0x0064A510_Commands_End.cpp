class CommandTarget
{
  public:
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC(int a);
};

class Commands
{
  public:
    int pad0[0x6c / 4];
    CommandTarget *target; // +0x6C
    void End(int a);
};

// FUNCTION: 0x0064A510
void Commands::End(int a)
{
    target->unkC(a);
}
