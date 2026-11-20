namespace GMemory {
void* __stdcall Alloc(unsigned int size);
void __stdcall Free(void* ptr);
}

struct Outer;
void __fastcall FUN_00964E90(Outer* self);

struct Outer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void OnDataChanged();
    char pad[0x6a - 4];
    unsigned char flags;
    char pad2[0xa0 - 0x6b];
    unsigned int* data;
    void SetData(const unsigned int* p);
};

// Sets or clears an optional 16-byte block at +0xA0, notifying via virtual slot 0x3c when presence changes.
// FUNCTION: 0x00965500
void Outer::SetData(const unsigned int* p)
{
    unsigned int* old = data;
    bool changed = (p != 0) != (old != 0);
    if (p == 0) {
        GMemory::Free(old);
        flags &= 0xfe;
        data = 0;
    } else {
        if (old == 0) {
            data = (unsigned int*)GMemory::Alloc(0x10);
        }
        unsigned int* d = data;
        d[0] = p[0];
        d[1] = p[1];
        d[2] = p[2];
        d[3] = p[3];
        flags |= 1;
    }
    if (changed)
        OnDataChanged();
    FUN_00964E90(this);
}
