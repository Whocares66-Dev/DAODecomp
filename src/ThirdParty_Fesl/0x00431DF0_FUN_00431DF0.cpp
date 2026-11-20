// Frees the buffer at +0x92c of the owner's owner through the Fesl allocator.
namespace Fesl {
struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void Free(void* p, int flags);
    static Allocator* GetInstance();
};
}

struct FeslInner {
    char pad[0x92c];
    void* buffer;
};
struct FeslMid {
    char pad[0x7c];
    FeslInner* inner;
};
struct FeslObj {
    int unk0;
    FeslMid* mid;
    void FUN_00431DF0(int unused);
};

// FUNCTION: 0x00431DF0
void FeslObj::FUN_00431DF0(int unused)
{
    FeslInner* inner = mid->inner;
    if (inner->buffer != 0) {
        Fesl::Allocator::GetInstance()->Free(inner->buffer, 0);
        inner->buffer = 0;
    }
}
