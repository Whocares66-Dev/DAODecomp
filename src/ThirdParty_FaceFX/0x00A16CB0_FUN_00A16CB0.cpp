// best attempt, score 8 (0 = match), Claude Sonnet (subscription): BYTES MATCH
// (0 bytes differ, score 8). Only remaining problems: checker flags
// _ehhandler$??0FUN_00A16CB0 (0x00AC94C9) and _ehfuncinfo$ (0x00BE4BB8) as
// 'names differ' against unnamed address-library rows (name empty) - a
// checker/name issue, not code. NAME: 0x00AC94C9 and 0x00BE4BB8 are compiler EH
// handler/funcinfo rows with empty names; cannot be declared in C++. Source:
// base FxArrayBase (data,capacity,size; allocating ctor; user dtor so EH state
// 0) + derived array copy ctor looping placement-new of FUN_00A1C5C0 copy ctor;
// src reference declared before dst. PROPOSE: 0x00A16CB0
// FxArray<FUN_00A1C5C0>::FxArray | copy ctor: allocates FxAlloc(n*20),
// copy-constructs each 20-byte element via 0x00A1C5C0
struct FUN_00A1C5C0
{
    float x;
    float y;
    float z;
    float w;
    int unk10;
    FUN_00A1C5C0(const FUN_00A1C5C0 &other);
};

namespace OC3Ent
{
namespace Face
{
void *__cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void *, unsigned int);
} // namespace Face
} // namespace OC3Ent

inline void *operator new(unsigned int, void *p)
{
    return p;
}
inline void operator delete(void *, void *)
{
}

struct FxArrayBase
{
    FUN_00A1C5C0 *data;
    unsigned int capacity;
    unsigned int size;
    FxArrayBase(unsigned int n)
    {
        FUN_00A1C5C0 *p;
        if (n == 0)
            p = 0;
        else
            p = (FUN_00A1C5C0 *)OC3Ent::Face::FxAlloc(n * sizeof(FUN_00A1C5C0));
        data = p;
        capacity = n;
        size = 0;
    }
    ~FxArrayBase();
};
// The exe's unwind action for this base is 0x00A16C50 (the same code as
// FxArray<FxAnimCurve::Key>::~FxArray; the elements' destructor is empty).
FxArrayBase::~FxArrayBase()
{
    OC3Ent::Face::FxFree(data, capacity * sizeof(FUN_00A1C5C0));
    data = 0;
    size = 0;
    capacity = 0;
}
struct FUN_00A16CB0 : FxArrayBase
{
    FUN_00A16CB0(const FUN_00A16CB0 &other);
};

// Copy constructor of an array of 20-byte elements (FaceFX FxArray).
// FUNCTION: 0x00A16CB0
FUN_00A16CB0::FUN_00A16CB0(const FUN_00A16CB0 &other) : FxArrayBase(other.size)
{
    while (size < other.size)
    {
        const FUN_00A1C5C0 &src = other.data[size];
        FUN_00A1C5C0 *dst = &data[size];
        new (dst) FUN_00A1C5C0(src);
        ++size;
    }
}
