struct Embedded { void FUN_0095CEE0(int); };
struct Object { int unk0, unk4, unk8; float unkC, unk10; Embedded embedded; void FUN_0095D190(float, float, int, int, int); };
// FUNCTION: 0x0095D190
void Object::FUN_0095D190(float a, float b, int c, int d, int e) {
    unkC = a; unk10 = b; unk0 = c; unk4 = d; unk8 = e; embedded.FUN_0095CEE0(0);
}
