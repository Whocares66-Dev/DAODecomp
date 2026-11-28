struct Wrapped;
struct Holder
{
    int unk0;
    Wrapped *unk4;
};
struct Wrapped
{
    unsigned char value;
    void Initialize();
};
// FUNCTION: 0x009BE430
void FUN_009BE430(Holder *holder)
{
    Wrapped *p = holder->unk4;
    p->Initialize();
    p->value = 1;
}
