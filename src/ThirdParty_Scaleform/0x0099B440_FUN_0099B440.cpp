// Candidate for 0x0099B440 FUN_0099B440. Check: python tools/daocheck.py <this file>
// Forwards to a member at +4 (the callee's this), passing the pointer at +8.

struct Callee {
    void FUN_00984280(void* arg);
};

struct Holder {
    char pad0[4];
    Callee* target;   // +4
    void* arg;        // +8
};

// FUNCTION: 0x0099B440
void FUN_0099B440(Holder* h)
{
    h->target->FUN_00984280(h->arg);
}
