// Candidate for 0x00433580 FUN_00433580. Check: python tools/daocheck.py <this file>
// Tail-calls FUN_00433210 on the object at +0x48 of the global pointer, passing FUN_00437b60.

void FUN_00437b60();

class Obj48 {
public:
    void FUN_00433210(void (*cb)());
};

struct Holder {
    char pad0[0x48];
    Obj48 obj48;
};

extern Holder* DAT_00c1da20;

// FUNCTION: 0x00433580
void __stdcall FUN_00433580(int unused)
{
    DAT_00c1da20->obj48.FUN_00433210(FUN_00437b60);
}
