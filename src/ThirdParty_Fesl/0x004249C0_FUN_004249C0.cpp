extern "C" int __cdecl printf(const char *format, ...);

struct FeslAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void *Alloc(unsigned int size, int flags);
    virtual void Free(void *p, int flags);
};
struct FeslLog {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void __cdecl Print(void *p, const char *msg);
};

extern FeslAllocator *DAT_00C1D9E0;
extern FeslLog *DAT_00C1D9E8;

namespace DirtySDK {
void Base64Encode(unsigned int len, const char *in, char *out);
}

struct FeslObj {
    void FUN_004248C0(int a, char *buf, unsigned int size);
    void FUN_004249C0(int a, const char *in, unsigned int len);
};

// Base64-encodes a buffer into a temporary allocation and passes it on.
// FUNCTION: 0x004249C0
void FeslObj::FUN_004249C0(int a, const char *in, unsigned int len)
{
    unsigned int size;
    char *buf;
    unsigned int enc = ((len + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    size = enc + 1;
    buf = (char *)DAT_00C1D9E0->Alloc(size, 2);
    if (!buf) {
        DAT_00C1D9E8->Print(buf, "--- out of memory\n");
        return;
    }
    DirtySDK::Base64Encode(len, in, buf);
    FUN_004248C0(a, buf, size);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->Free(buf, 2);
}
