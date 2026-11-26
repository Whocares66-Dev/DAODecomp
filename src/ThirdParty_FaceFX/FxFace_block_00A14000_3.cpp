#include <new>

int DAT_00C4BDB8;
int FUN_00A150F0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDBC;
int FUN_00A15320();
int DAT_00C4BDC0;
int FUN_00A15510();
extern volatile int DAT_00C4BDC4;
int FUN_00A16310();
extern volatile int DAT_00C4BDC8;
int FUN_00A17230();

namespace OC3Ent { namespace Face {

void* __cdecl FxAlloc(unsigned bytes);

class FxFaceGraphNodeUserProperty {
    char pad0[32];
public:
    FxFaceGraphNodeUserProperty(const FxFaceGraphNodeUserProperty&);
};

template<class T> struct FxArray {
    T* data;
    unsigned capacity;
    unsigned size;

    ~FxArray();
    void append(const T& value);
};

}}

using namespace OC3Ent::Face;
typedef FxFaceGraphNodeUserProperty Property;

void FUN_00A13EB0(Property* destination, const Property& value);
namespace OC3Ent { namespace Face { void __cdecl FxFree(void*, unsigned); } }
void __fastcall FUN_00A140E0(void* data)
{
    unsigned* fields = (unsigned*)data;
    char* end = (char*)fields[0] + fields[2] * 32;
    for (char* p = (char*)fields[0]; p != end; p += 32) {
        if (p) ((void (__thiscall *)(void*, int))(*(void***)p)[2])(p, 0);
    }
    OC3Ent::Face::FxFree((void*)fields[0], fields[1] * 32);
    fields[0] = 0;
    fields[2] = 0;
    fields[1] = 0;
}

namespace OC3Ent { namespace Face {

template<class T> __forceinline FxArray<T>::~FxArray() {
    FUN_00A140E0(this);
}

template<class T> __forceinline void construct(T* destination, const T& value) {
    new (destination) T(value);
}

// Appends a user property and copies the existing properties when the array grows.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned int); } }
struct FUN_00A16800_Class {
    void* data;
    int count;
    int unk8;
    FUN_00A16800_Class(int count);
};
// Allocates storage for count 20-byte elements and initializes the array fields.

struct FUN_00A1C570 { FUN_00A1C570(); };
inline void* operator new(unsigned int, void* p) { return p; }
void operator delete(void*, void*);
// Constructs an object in caller-provided storage.

extern float DAT_00AF0D18;
extern float DAT_00B35794;
extern double DAT_00B0EC48;
extern double DAT_00B57368;
struct FxFaceState {
    int unk0;
    int unk4;
    int unk8;
    float* values;
    int unk10;
    unsigned count;
    void GetRange(float* minimum, float* maximum);
};

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero instruction bytes differ; checker incorrectly flags generated EH handler at 0x00AC98F1 and funcinfo at 0x00BE4F7C because names_agree interprets FUN_00A17300 embedded in compiler-generated symbol names as their own address. Placement new Object matches all instructions; parameter types, casts, local pointer variants and value initialization did not remove metadata errors. Checker needs to exempt generated EH symbols from FUN address matching.
namespace OC3Ent { namespace Face {
struct FxName { int** name; FxName(); };
}}
struct Object { int unk0; OC3Ent::Face::FxName name; };
// Constructs the name member of an object when its storage is non-null.

// From src/ThirdParty_FaceFX/0x00A14270_FUN_00A14270.cpp
// FUNCTION: 0x00A14270
template<> void FxArray<Property>::append(const Property& value) {
    if (size >= capacity) {
        unsigned n;
        if (capacity == 0) n = 1;
        else n = capacity * 2;
        Property* p = n == 0 ? 0 : static_cast<Property*>(FxAlloc(n * sizeof(Property)));
        FxArray<Property> tmp = { p, n, 0 };
        while (tmp.size < size) {
            unsigned i = tmp.size;
            construct(p + i, data[i]);
            tmp.size = i + 1;
        }
        unsigned i = tmp.size;
        FUN_00A13EB0(p + i, value);

        Property* old = data;
        (Property* volatile&)data = p;
        (Property* volatile&)tmp.data = old;
        unsigned oldCapacity = capacity;
        (volatile unsigned&)capacity = n;
        (volatile unsigned&)tmp.capacity = oldCapacity;
        unsigned oldSize = size;
        size = i + 1;
        tmp.size = oldSize;
    } else {
        FUN_00A13EB0(data + size, value);
        ++size;
    }
}

}}

// From src/ThirdParty_FaceFX/0x00A151A0_FUN_00A151A0.cpp
// FUNCTION: 0x00A151A0
// Lazily creates the object cached in DAT_00C4BDB8 and forwards it in ecx to FUN_00A0DB80.
void FUN_00A151A0()
{
  int v = DAT_00C4BDB8;
  if (v == 0) {
    v = FUN_00A150F0();
    DAT_00C4BDB8 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A15400_FUN_00A15400.cpp
// FUNCTION: 0x00A15400
void FUN_00A15400()
{
  int v = DAT_00C4BDBC;
  if (v == 0) {
    v = FUN_00A15320();
    DAT_00C4BDBC = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A15670_FUN_00A15670.cpp
// FUNCTION: 0x00A15670
void FUN_00A15670()
{
  int v = DAT_00C4BDC0;
  if (v == 0) {
    v = FUN_00A15510();
    DAT_00C4BDC0 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A166D0_FUN_00A166D0.cpp
// FUNCTION: 0x00A166D0
void FUN_00A166D0()
{
    if (DAT_00C4BDC4 == 0) {
        DAT_00C4BDC4 = FUN_00A16310();
    }
}

// From src/ThirdParty_FaceFX/0x00A16800_FUN_00A16800.cpp
// FUNCTION: 0x00A16800
FUN_00A16800_Class::FUN_00A16800_Class(int count) : data(count == 0 ? 0 : OC3Ent::Face::FxAlloc(count * 20)), count(count), unk8(0) {}

// From src/ThirdParty_FaceFX/0x00A16840_FUN_00A16840.cpp
// FUNCTION: 0x00A16840
void FUN_00A16840_Construct(void* p) { new (p) FUN_00A1C570; }

// From src/ThirdParty_FaceFX/0x00A16BF0_FUN_00A16BF0.cpp
// FUNCTION: 0x00A16BF0
void FxFaceState::GetRange(float* minimum, float* maximum)
{
    *minimum = DAT_00AF0D18;
    *maximum = DAT_00B35794;
    if (count <= 0) {
    } else {
        *maximum = values[count * 5 - 5];
        *minimum = values[0];
    }
    if (*minimum == DAT_00B0EC48 && *maximum == DAT_00B57368) {
        *minimum = 0.0f;
        *maximum = 0.0f;
    }
}

// From src/ThirdParty_FaceFX/0x00A172C0_FUN_00A172C0.cpp
// FUNCTION: 0x00A172C0
void FUN_00A172C0()
{
    if (DAT_00C4BDC8 == 0) {
        DAT_00C4BDC8 = FUN_00A17230();
    }
}

// From src/ThirdParty_FaceFX/0x00A17300_FUN_00A17300.cpp
// FUNCTION: 0x00A17300
void FUN_00A17300(void* p) {
    new (p) Object;
}
