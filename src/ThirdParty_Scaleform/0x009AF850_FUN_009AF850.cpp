struct Obj { int unk0; int unk4; };
int FUN_009AF480(int a, int b, int c);
// FUNCTION: 0x009AF850
int FUN_009AF850(Obj* p, int b, int c) {
    int r = FUN_009AF480((int)p, b, c);
    if (r == p->unk4) return r + (~0);
    return r;
}
