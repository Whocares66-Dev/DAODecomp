namespace GMemory { void* __stdcall Alloc(unsigned); }
inline void* operator new(unsigned size) { return GMemory::Alloc(size); }
struct CopyTarget {
    unsigned a, b;
    double c, d, e;
    float f, g, h, i, j, k;
    CopyTarget(const CopyTarget& other) throw();
    CopyTarget& operator=(const CopyTarget& o) { a=o.a; b=o.b; c=o.c; d=o.d; e=o.e; f=o.f; g=o.g; h=o.h; i=o.i; j=o.j; k=o.k; return *this; }
};
struct FUN_0097C210_Class {
    char pad0[0x84];
    CopyTarget* unk84;
    void FUN_0097C210(const CopyTarget& other);
};
// Copies the supplied values into the existing or newly allocated object.
// FUNCTION: 0x0097C210
void FUN_0097C210_Class::FUN_0097C210(const CopyTarget& other) {
    if (unk84) *unk84 = other;
    else unk84 = new CopyTarget(other);
}

