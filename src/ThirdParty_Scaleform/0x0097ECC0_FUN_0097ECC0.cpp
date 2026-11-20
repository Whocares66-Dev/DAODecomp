struct Tail {
    int a, b, c;
    void FUN_00924FF0(const void* p);
};
struct FUN_0097ECC0_Type {
    int value;
    int words[4];
    Tail tail;
    FUN_0097ECC0_Type(const int* p, int v);
};
// FUNCTION: 0x0097ECC0
FUN_0097ECC0_Type::FUN_0097ECC0_Type(const int* p, int v) : value(v) {
    words[0] = p[0]; words[1] = p[1]; words[2] = p[2]; words[3] = p[3];
    Tail* t = &tail;
    t->a = 0; t->b = 0; t->c = 0;
    t->FUN_00924FF0(p + 4);
}
