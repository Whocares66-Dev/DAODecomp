struct Sub { unsigned int value; };
struct Inner { char pad[0x10]; Sub state; };
struct Msg { unsigned int a; unsigned int b; };
struct Target {
    virtual void vf0();
    virtual void Send(int id, Msg* m);
    char pad[0x78];
    Inner* inner;
    char pad2[0xAA];
    char flag;
    void FUN_00433B10(int a, int b, int c, const char* s);
};
struct Owner { int unk0; Target* target; };

__forceinline unsigned int Load(Sub* s) { return *(volatile unsigned int*)&s->value; }

// Sends a state message through the target unless it is busy.
// FUNCTION: 0x00433F20
struct Fn : Owner {
    bool Run(unsigned int param);
};
bool Fn::Run(unsigned int param)
{
    Target* t = target;
    unsigned int st = Load(&t->inner->state);
    if ((st == 0 || st == 1) && t->flag == 0) {
        if (st == 1) {
            Msg m;
            m.a = st;
            m.b = param;
            t->Send(0x10, &m);
            return true;
        }
        t->FUN_00433B10(-220, 2, 5, "");
        return true;
    }
    return false;
}
