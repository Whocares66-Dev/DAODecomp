#include <new>

int DAT_00C4BD68;
int FUN_00A10030();
void __fastcall FUN_00A0DB80(int self);
extern volatile int DAT_00C4BD6C;
int FUN_00A10120();
int DAT_00C4BD74;
int FUN_00A10250();
int DAT_00C4BD78;
int FUN_00A102E0();
extern volatile int DAT_00C4BD7C;
int FUN_00A10370();
extern volatile int DAT_00C4BD80;
int FUN_00A10400();
extern volatile int DAT_00C4BD84;
int FUN_00A10490();
extern volatile int DAT_00C4BD88;
int FUN_00A10520();
extern volatile int DAT_00C4BD90;
int FUN_00A10640();

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
class FxObject;
class FxClass {
public:
 int unk0[6];
 static void* operator new(unsigned int n) { return FxAlloc(n); }
 static void operator delete(void*, unsigned int);
 FxClass(const char*, FxClass*, int, int, FxObject* (__cdecl*)());
};
} }
extern OC3Ent::Face::FxClass* DAT_00C4BDA4;
OC3Ent::Face::FxClass* fun_00A12DC0();
OC3Ent::Face::FxObject* __cdecl FUN_004137B0();
// Creates class metadata for FxLinkFn.

struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
struct FaceFXValue { FaceFXRefPtr ptr; float value; };
namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
template<class T> struct FxArray;
void __fastcall FUN_00A0CCF0(FxArray<FaceFXValue>*);

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    explicit FxArray(unsigned n) {
        if (n == 0) data = 0;
        else data = static_cast<T*>(FxAlloc(n * sizeof(T)));
        capacity = n;
        size = 0;
    }
    ~FxArray() { FUN_00A0CCF0(this); }
    void FUN_00A108E0_Grow(unsigned n);
};

void FxFree(void*, unsigned);
__declspec(noinline) void __fastcall FUN_00A0CCF0(FxArray<FaceFXValue>* array) {
    FaceFXValue* end = array->data + array->size;
    for (FaceFXValue* p = array->data; p != end; ++p) {
        if (p) p->~FaceFXValue();
    }
    FxFree(array->data, array->capacity * sizeof(FaceFXValue));
    array->data = 0;
    array->size = array->capacity = 0;
}

template<class T> __forceinline void Swap(T& lhs, T& rhs) {
    T old = lhs;
    lhs = rhs;
    rhs = old;
}

// Grows the link function's parameter array and copy-constructs its name/value pairs.

// From src/ThirdParty_FaceFX/0x00A10100_FUN_00A10100.cpp
// FUNCTION: 0x00A10100
void FUN_00A10100()
{
  int v = DAT_00C4BD68;
  if (v == 0) {
    v = FUN_00A10030();
    DAT_00C4BD68 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A10120_FUN_00A10120.cpp
// FUNCTION: 0x00A10120
OC3Ent::Face::FxClass* fun_00A10120() {
 return new OC3Ent::Face::FxClass("FxLinkFn", 0, (int)(DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = fun_00A12DC0())), 0x24, FUN_004137B0);
}

// From src/ThirdParty_FaceFX/0x00A108E0_FUN_00A108E0.cpp
// FUNCTION: 0x00A108E0
template<> void FxArray<FaceFXValue>::FUN_00A108E0_Grow(unsigned n) {
    if (n > capacity) {
        FxArray temp(n);
        while (temp.size < size) {
            const FaceFXValue* source = data + temp.size;
            FaceFXValue* destination = temp.data + temp.size;
            new (destination) FaceFXValue(*source);
            ++temp.size;
        }
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    }
}
}}

// From src/ThirdParty_FaceFX/0x00A10D20_FUN_00A10D20.cpp
// FUNCTION: 0x00A10D20
void FUN_00A10D20()
{
    if (DAT_00C4BD6C == 0) {
        DAT_00C4BD6C = FUN_00A10120();
    }
}

// From src/ThirdParty_FaceFX/0x00A10E30_FUN_00A10E30.cpp
// FUNCTION: 0x00A10E30
void FUN_00A10E30()
{
  int v = DAT_00C4BD74;
  if (v == 0) {
    v = FUN_00A10250();
    DAT_00C4BD74 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A10EF0_FUN_00A10EF0.cpp
// FUNCTION: 0x00A10EF0
void FUN_00A10EF0()
{
  int v = DAT_00C4BD78;
  if (v == 0) {
    v = FUN_00A102E0();
    DAT_00C4BD78 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A10F90_FUN_00A10F90.cpp
// FUNCTION: 0x00A10F90
void FUN_00A10F90()
{
    if (DAT_00C4BD7C == 0) {
        DAT_00C4BD7C = FUN_00A10370();
    }
}

// From src/ThirdParty_FaceFX/0x00A11060_FUN_00A11060.cpp
// FUNCTION: 0x00A11060
void FUN_00A11060()
{
    if (DAT_00C4BD80 == 0) {
        DAT_00C4BD80 = FUN_00A10400();
    }
}

// From src/ThirdParty_FaceFX/0x00A11130_FUN_00A11130.cpp
// FUNCTION: 0x00A11130
void FUN_00A11130()
{
    if (DAT_00C4BD84 == 0) {
        DAT_00C4BD84 = FUN_00A10490();
    }
}

// From src/ThirdParty_FaceFX/0x00A11210_FUN_00A11210.cpp
// FUNCTION: 0x00A11210
void FUN_00A11210()
{
    if (DAT_00C4BD88 == 0) {
        DAT_00C4BD88 = FUN_00A10520();
    }
}

// From src/ThirdParty_FaceFX/0x00A112D0_FUN_00A112D0.cpp
// FUNCTION: 0x00A112D0
// Lazily initializes the global cache via FUN_00A105B0 on first use.
extern volatile int DAT_00C4BD8C;
int FUN_00A105B0();

void FUN_00A112D0()
{
    if (DAT_00C4BD8C == 0) {
        DAT_00C4BD8C = FUN_00A105B0();
    }
}

// From src/ThirdParty_FaceFX/0x00A113A0_FUN_00A113A0.cpp
// FUNCTION: 0x00A113A0
void FUN_00A113A0()
{
    if (DAT_00C4BD90 == 0) {
        DAT_00C4BD90 = FUN_00A10640();
    }
}
