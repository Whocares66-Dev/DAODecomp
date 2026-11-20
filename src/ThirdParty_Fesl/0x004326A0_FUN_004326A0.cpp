namespace Fesl {
struct Allocator {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* Allocate(int size, int flags);
    virtual void Free(void* p, int flags);
    static Allocator* GetInstance();
};
}
struct FeslInner {
    char pad[0x92c];
    void* unk92C;
    void* FUN_004326A0(int size);
};
// Frees the existing buffer and allocates a replacement for a positive size.
// FUNCTION: 0x004326A0
void* FeslInner::FUN_004326A0(int size)
{
    if (unk92C) {
        Fesl::Allocator::GetInstance()->Free(unk92C, 0);
        unk92C = 0;
    }
    if (size > 0)
        unk92C = Fesl::Allocator::GetInstance()->Allocate(size, 0);
    return unk92C;
}
