// Candidate for 0x00936FC0 FUN_00936FC0. Check: python tools/daocheck.py <this file>

struct State;
void __fastcall FUN_00925520(State* s);

struct Target {
    void FUN_00982B90(int v);
};

struct Owner936FC0 {
    int pad0[2];
    Target* cur;      // +0x08
    int pad1;         // +0x0c
    unsigned limit;   // +0x10
    void Method(int* p);
};

// Steps the cursor by 0x10; past the limit, refills through FUN_00925520; then forwards *p to the cursor's target.
// FUNCTION: 0x00936FC0
void Owner936FC0::Method(int* p) {
    cur = (Target*)((char*)cur + 0x10);
    if ((unsigned)cur >= limit) FUN_00925520((State*)&cur);
    if (cur != 0) cur->FUN_00982B90(*p);
}
