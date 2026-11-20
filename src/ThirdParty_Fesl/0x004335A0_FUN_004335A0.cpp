// Candidate for 0x004335A0 FUN_004335A0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

// Stand-in layout: +0x30..0x6F is an embedded object (its address is passed as `this`),
// +0x70 is a pointer to a sub-object that, when null, falls back to the embedded one.
struct FeslSub {
    char pad0[0x40];
    void FUN_00433210(void (*cb)());   // 0x00433210: thiscall, one stack argument
};

struct FeslParent {
    char pad0[0x30];
    FeslSub sub30;
    FeslSub* ptr70;
};

struct FeslOwner {
    char pad0[4];
    FeslParent* parent;     // +4
    char pad8[0xC];
    char flag14;           // +0x14: set until the sub-object has been released
};

void FUN_00437b90();

// FUNCTION: 0x004335A0
void __fastcall FUN_004335A0(FeslOwner* self)
{
    if (self->flag14 != 0) {
        FeslParent* p = self->parent;
        FeslSub* target = p->ptr70;
        if (target == 0) {
            target = &p->sub30;
        }
        target->FUN_00433210(FUN_00437b90);
        self->flag14 = 0;
    }
}
