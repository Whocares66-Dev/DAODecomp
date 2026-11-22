// The placement tag preserves the allocation expression's temporary lifetime.
struct FxTag { FxTag() {} };
__forceinline void* operator new(unsigned, void* p, FxTag) { return p; }
void operator delete(void*, void*, FxTag);
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
class FxName { struct Entry* entry; };
class FxClass;
class FxLinkFn {
public:
    virtual ~FxLinkFn();
    FxName name;
};
template<class T> class FxArray {
public:
    T* data;
    unsigned capacity, size;
    void FUN_00A10B20(unsigned);
    // Appending copies the value; it does not retain the reference to the pointer.
    __declspec(noalias) void FUN_00A0E430(T const&);
    FxArray(unsigned n = 0) : data(0), capacity(0), size(0) {
        if (n) FUN_00A10B20(n);
    }
};
class FxLinearLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxLinearLinkFn();
};
class FxQuadraticLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxQuadraticLinkFn();
};
class FxCubicLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxCubicLinkFn();
};
class FxSqrtLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxSqrtLinkFn();
};
class FxNegateLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxNegateLinkFn();
};
class FxInverseLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxInverseLinkFn();
};
class FxOneClampLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxOneClampLinkFn();
};
class FxConstantLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxConstantLinkFn();
};
class FxCorrectiveLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxCorrectiveLinkFn();
};
class FxNullLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxNullLinkFn(const char*);
};
class FxClampedLinearLinkFn : public FxLinkFn {
public:
    char pad8[52];
    static void* operator new(unsigned n) { return FxAlloc(n); }
    static void operator delete(void*, unsigned);
    FxClampedLinearLinkFn();
};
} }
using namespace OC3Ent::Face;
extern FxClass* DAT_00C4BD6C;
extern FxArray<FxLinkFn*>* DAT_00C4BD70;
extern FxClass* DAT_00C4BD74;
extern FxClass* DAT_00C4BD78;
extern FxClass* DAT_00C4BD7C;
extern FxClass* DAT_00C4BD80;
extern FxClass* DAT_00C4BD84;
extern FxClass* DAT_00C4BD88;
extern FxClass* DAT_00C4BD8C;
extern FxClass* DAT_00C4BD90;
extern FxClass* DAT_00C4BD94;
extern FxClass* DAT_00C4BD98;
extern FxClass* DAT_00C4BD9C;

FxClass* FUN_00A10120();
FxClass* FUN_00A10250();
FxClass* FUN_00A102E0();
FxClass* FUN_00A10370();
FxClass* FUN_00A10400();
FxClass* FUN_00A10490();
FxClass* FUN_00A10520();
FxClass* FUN_00A105B0();
FxClass* FUN_00A10640();
FxClass* FUN_00A106D0();
FxClass* FUN_00A10760();
FxClass* FUN_00A107F0();
FxLinkFn* FUN_00A101C0(const FxName*);
__forceinline void RegisterLinkFunction(FxLinkFn* p) {
    if (p) {
        FUN_00A101C0(&p->name);
        DAT_00C4BD70->FUN_00A0E430(p);
    }
}

// Initializes and registers the built-in link functions.
// FUNCTION: 0x00A12450
void FUN_00A12450() {
    if (!DAT_00C4BD70) {
        if (!DAT_00C4BD6C) DAT_00C4BD6C = FUN_00A10120();
        DAT_00C4BD70 = (FxArray<FxLinkFn*>*)FxAlloc(sizeof(FxArray<FxLinkFn*>));
        new (DAT_00C4BD70, FxTag()) FxArray<FxLinkFn*>;
        DAT_00C4BD70->FUN_00A10B20(12);

        if (!DAT_00C4BD74) DAT_00C4BD74 = FUN_00A10250();
        if (!DAT_00C4BD78) DAT_00C4BD78 = FUN_00A102E0();
        RegisterLinkFunction(new FxLinearLinkFn());
        if (!DAT_00C4BD7C) DAT_00C4BD7C = FUN_00A10370();
        RegisterLinkFunction(new FxQuadraticLinkFn());
        if (!DAT_00C4BD80) DAT_00C4BD80 = FUN_00A10400();
        RegisterLinkFunction(new FxCubicLinkFn());
        if (!DAT_00C4BD84) DAT_00C4BD84 = FUN_00A10490();
        RegisterLinkFunction(new FxSqrtLinkFn());
        if (!DAT_00C4BD88) DAT_00C4BD88 = FUN_00A10520();
        RegisterLinkFunction(new FxNegateLinkFn());
        if (!DAT_00C4BD8C) DAT_00C4BD8C = FUN_00A105B0();
        RegisterLinkFunction(new FxInverseLinkFn());
        if (!DAT_00C4BD90) DAT_00C4BD90 = FUN_00A10640();
        RegisterLinkFunction(new FxOneClampLinkFn());
        if (!DAT_00C4BD94) DAT_00C4BD94 = FUN_00A106D0();
        RegisterLinkFunction(new FxConstantLinkFn());
        if (!DAT_00C4BD98) DAT_00C4BD98 = FUN_00A10760();
        RegisterLinkFunction(new FxCorrectiveLinkFn());
        RegisterLinkFunction(new FxNullLinkFn("custom"));
        RegisterLinkFunction(new FxNullLinkFn("perlin noise"));
        if (!DAT_00C4BD9C) DAT_00C4BD9C = FUN_00A107F0();
        RegisterLinkFunction(new FxClampedLinearLinkFn());
    }
}
