struct RefCounted { int pad[3]; int refs; };
struct Source { int** vtable; };
struct FUN_009CBE80_Class {
    int pad0[3];
    int a, b, c, d;
    RefCounted* ref;
    int e, f, g;
    int pad2c;
    volatile float value;
    int h, i;
    unsigned char flag0, flag1;
    int pad1[2];
    void FUN_00980E00(void*, int);
    FUN_009CBE80_Class(void* p, Source* s);
};

// Initializes fields and retains the reference supplied by the source.
// FUNCTION: 0x009CBE80
FUN_009CBE80_Class::FUN_009CBE80_Class(void* p, Source* s) {
    FUN_00980E00(p, 0);
    a = 0; b = 0; c = 0; d = 0;
    ref = reinterpret_cast<RefCounted*>(s->vtable[4]);
    ++ref->refs;
    e = 0; f = 0; g = 0;
    value = 0.0f;
    pad2c = 0;
    h = 0; i = 0;
    flag1 = 0;
    flag0 = 1;
}



