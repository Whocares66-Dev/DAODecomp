// Factory: allocates and constructs an FxOneClampLinkFn.
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
} }

extern void* DAT_00C4BD6C;
void* FUN_00A10120();
int Stub_ReturnZero();

struct FxLinkFn {
    FxLinkFn(const char* name, void* a, void* desc, int size, int (*fn)());
    void* operator new(unsigned int n) { return OC3Ent::Face::FxAlloc(n); }
    void operator delete(void*) {}
    int pad[6];
};

static __forceinline void* GetDesc()
{
    if (!DAT_00C4BD6C)
        DAT_00C4BD6C = FUN_00A10120();
    return DAT_00C4BD6C;
}

// FUNCTION: 0x00A10640
FxLinkFn* FxOneClampLinkFn_Create()
{
    return new FxLinkFn("FxOneClampLinkFn", 0, GetDesc(), 0x3c, Stub_ReturnZero);
}
