// Candidate for 0x0097B360 FUN_0097B360. Check: python tools/daocheck.py <this file>

// Stand-in for the class of param_1 (callee's owner; ecx = param_1 at the call).
class ScaleformTarget {
public:
    void FUN_0094D400(void* p);
};

// Stand-in owner: a flag at +4 and a sub-object at +0xc.
class ScaleformOwner {
public:
    int unk0;
    volatile int flag4;
    int unk8;
    int unk0C;

    // Calls param->FUN_0094D400(&unk0C) when flag4 is zero.
    void Method(ScaleformTarget* param_1);
};

// FUNCTION: 0x0097B360
void ScaleformOwner::Method(ScaleformTarget* param_1)
{
    if (flag4 == 0) {
        param_1->FUN_0094D400(&unk0C);
    }
}
