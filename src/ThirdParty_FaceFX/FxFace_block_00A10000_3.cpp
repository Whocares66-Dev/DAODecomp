#include <new>

int DAT_00C4BD7C;
int FUN_00A10370();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BD80;
int FUN_00A10400();
int DAT_00C4BD84;
int FUN_00A10490();
int DAT_00C4BD88;
int FUN_00A10520();
int DAT_00C4BD8C;
int FUN_00A105B0();
int DAT_00C4BD90;
int FUN_00A10640();
extern volatile int DAT_00C4BD94;
int FUN_00A106D0();
extern volatile int DAT_00C4BD98;
int FUN_00A10760();
extern volatile int DAT_00C4BD9C;
int FUN_00A107F0();
extern volatile int DAT_00C4BDA0;
int FUN_00A12A70();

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
extern OC3Ent::Face::FxClass* DAT_00C4BD6C;
OC3Ent::Face::FxClass* fun_00A10120();
OC3Ent::Face::FxObject* __cdecl FUN_004137B0();
// Creates class metadata for FxNullLinkFn.

struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
struct FaceFXValue { FaceFXRefPtr ptr; float value; };
void FUN_00A10880(FaceFXValue*, const FaceFXValue*);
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
    void FUN_00A109D0(const T& value);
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

// Appends a link-function parameter, copying the existing parameters if the array grows.

// From src/ThirdParty_FaceFX/0x00A10250_FUN_00A10250.cpp
// FUNCTION: 0x00A10250
OC3Ent::Face::FxClass* fun_00A10250() {
 return new OC3Ent::Face::FxClass("FxNullLinkFn", 0, (int)(DAT_00C4BD6C ? DAT_00C4BD6C : (DAT_00C4BD6C = fun_00A10120())), 0x3c, FUN_004137B0);
}

// From src/ThirdParty_FaceFX/0x00A109D0_FUN_00A109D0.cpp
// FUNCTION: 0x00A109D0
template<> void FxArray<FaceFXValue>::FUN_00A109D0(const FaceFXValue& value) {
    if (size >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.size < size) {
            const FaceFXValue* source = data + temp.size;
            FaceFXValue* destination = temp.data + temp.size;
            new (destination) FaceFXValue(*source);
            ++temp.size;
        }
        FUN_00A10880(temp.data + temp.size, &value);
        ++temp.size;
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    } else {
        FUN_00A10880(data + size, &value);
        ++size;
    }
}
}}

// From src/ThirdParty_FaceFX/0x00A10FB0_FUN_00A10FB0.cpp
// FUNCTION: 0x00A10FB0
void FUN_00A10FB0()
{
  int v = DAT_00C4BD7C;
  if (v == 0) {
    v = FUN_00A10370();
    DAT_00C4BD7C = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11080_FUN_00A11080.cpp
// FUNCTION: 0x00A11080
void FUN_00A11080()
{
  int v = DAT_00C4BD80;
  if (v == 0) {
    v = FUN_00A10400();
    DAT_00C4BD80 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11150_FUN_00A11150.cpp
// FUNCTION: 0x00A11150
void FUN_00A11150()
{
  int v = DAT_00C4BD84;
  if (v == 0) {
    v = FUN_00A10490();
    DAT_00C4BD84 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11230_FUN_00A11230.cpp
// FUNCTION: 0x00A11230
void FUN_00A11230()
{
  int v = DAT_00C4BD88;
  if (v == 0) {
    v = FUN_00A10520();
    DAT_00C4BD88 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A112F0_FUN_00A112F0.cpp
// FUNCTION: 0x00A112F0
void FUN_00A112F0()
{
  int v = DAT_00C4BD8C;
  if (v == 0) {
    v = FUN_00A105B0();
    DAT_00C4BD8C = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A113C0_FUN_00A113C0.cpp
// FUNCTION: 0x00A113C0
void FUN_00A0B540()
{
  int v = DAT_00C4BD90;
  if (v == 0) {
    v = FUN_00A10640();
    DAT_00C4BD90 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A11460_FUN_00A11460.cpp
// FUNCTION: 0x00A11460
void FUN_00A11460()
{
    if (DAT_00C4BD94 == 0) {
        DAT_00C4BD94 = FUN_00A106D0();
    }
}

// From src/ThirdParty_FaceFX/0x00A11520_FUN_00A11520.cpp
// FUNCTION: 0x00A11520
void FUN_00A11520()
{
    if (DAT_00C4BD98 == 0) {
        DAT_00C4BD98 = FUN_00A10760();
    }
}

// From src/ThirdParty_FaceFX/0x00A115E0_FUN_00A115E0.cpp
// FUNCTION: 0x00A115E0
void FUN_00A115E0()
{
    if (DAT_00C4BD9C == 0) {
        DAT_00C4BD9C = FUN_00A107F0();
    }
}

// From src/ThirdParty_FaceFX/0x00A12B20_FUN_00A12B20.cpp
// FUNCTION: 0x00A12B20
void FUN_00A12B20()
{
    if (DAT_00C4BDA0 == 0) {
        DAT_00C4BDA0 = FUN_00A12A70();
    }
}
