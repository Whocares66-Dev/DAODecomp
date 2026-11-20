// Candidate for 0x00926F20 FUN_00926F20. Check: python tools/daocheck.py <this file>

// Advances a cursor by 0x10 bytes; when it has run past the end, calls the
// refill helper; then forwards p to the helper at the new cursor if it is set.

struct State;
void __fastcall FUN_00925520(State* s);
struct Target {
    void FUN_00982a50(void* b);   // thiscall: this = the cursor's value, b on the stack, ret 4
};

struct Cursor {
    int pad0[2];
    char* cur;   // +0x08
    int pad1;    // +0x0c
    char* end;   // +0x10
    void FUN_00926F20(void* p);
};

// FUNCTION: 0x00926F20
void Cursor::FUN_00926F20(void* p) {
    cur += 0x10;
    if (!(cur < end)) FUN_00925520((State*)&cur);
    if (cur != 0) ((Target*)cur)->FUN_00982a50(p);
}
