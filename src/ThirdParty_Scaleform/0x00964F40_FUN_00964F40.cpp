// Candidate for 0x00964F40 FUN_00964F40. Check: python tools/daocheck.py <this file>

struct Outer;
struct Payload { char pad[0x14]; int value; };

struct Inner {
    virtual void v0();
    virtual void v1();
    virtual int GetType();
    Outer* ToOuter();
};

struct Outer {
    char pad0[0x24];
    Outer* next;        // +0x24: the next node in the chain
    char pad1[0x6c - 0x28];
    Inner inner;        // +0x6c
    char pad2[0x1ac - 0x70];
    Payload* payload;   // +0x1ac
    int FUN_00964F40();
};

// Walks the chain from this and returns the value of the first node whose inner
// object reports a payload; 0 when none does.
// FUNCTION: 0x00964F40
int Outer::FUN_00964F40()
{
    Outer* p = this;
    while (p) {
        Outer* o = p->inner.ToOuter();
        if (o && o->payload)
            return o->payload->value;
        p = p->next;
    }
    return 0;
}
