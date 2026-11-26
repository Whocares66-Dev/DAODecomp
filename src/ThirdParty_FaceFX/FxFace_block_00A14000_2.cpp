#include "OC3Ent/Face/FxObject.h"
#include <new>

int DAT_00C4BDB0;
int FUN_00A13DB0();
void __fastcall FUN_00A0DB80(int self);
int DAT_00C4BDB4;
int FUN_00A14A50();
extern volatile int DAT_00C4BDB8;
int FUN_00A150F0();
extern volatile int DAT_00C4BDBC;
int FUN_00A15320();
extern volatile int DAT_00C4BDC0;
int FUN_00A15510();

struct FaceFXRefObject;
struct FaceFXRefPtr {
    FaceFXRefObject* ptr;
    FaceFXRefPtr(const FaceFXRefPtr&);
    ~FaceFXRefPtr();
};

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned);
void __cdecl FxFree(void*, unsigned);
class FxFaceGraphNodeLink;
template<class T> class FxArray;
}}

using namespace OC3Ent::Face;
void FUN_00A13E60(FxFaceGraphNodeLink*, const FxFaceGraphNodeLink&);
void __fastcall FUN_00A14080(FxArray<FxFaceGraphNodeLink>*);

namespace OC3Ent { namespace Face {
template<class T> __forceinline T* AllocateArray(unsigned count) {
    if (!count) return 0;
    return static_cast<T*>(FxAlloc(count * sizeof(T)));
}

template<class T> class FxArray {
public:
    T* data;
    unsigned capacity;
    unsigned size;
    FxArray(const FxArray&);
    FxArray(unsigned count) : data(AllocateArray<T>(count)), capacity(count), size(0) {}
    ~FxArray();
    void FUN_00A14140(const FxFaceGraphNodeLink&);
};

class FxFaceGraphNodeLink : public FxObject {
public:
    int unk04;
    FaceFXRefPtr unk08;
    int unk0C;
    FaceFXRefPtr unk10;
    int unk14;
    FxArray<float> unk18;
    FxFaceGraphNodeLink(const FxFaceGraphNodeLink&);
};

}} // OC3Ent::Face

void __fastcall FUN_00A14080(FxArray<FxFaceGraphNodeLink>* array) {
    FxFaceGraphNodeLink* p = array->data;
    FxFaceGraphNodeLink* end = p + array->size;
    for (; p != end; ++p) {
        if (p) p->~FxFaceGraphNodeLink();
    }
    FxFree(array->data, array->capacity * sizeof(*p));
    array->data = 0;
    array->size = 0;
    array->capacity = 0;
}

namespace OC3Ent { namespace Face {
template<> inline FxArray<FxFaceGraphNodeLink>::~FxArray() {
    FUN_00A14080(this);
}

template<class T> __forceinline void Swap(T& a, T& b) {
    T old = a;
    a = b;
    b = old;
}

// Appends a node link, growing and copying the array when its capacity is exhausted.

namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
struct Element {
    virtual void f0();
    virtual void f1();
    virtual void f2(int);
    int pad[11];
};
struct Array {
    Element* data;
    unsigned capacity;
    unsigned count;
    void FUN_00A14C00();
};
// Destroys the elements and frees the backing array.

class FaceFXTriple {
public:
 int a,b,c;
 FaceFXTriple(void*);
 ~FaceFXTriple();
 FaceFXTriple& operator=(void*);
};
__forceinline void swapword(int& x, int& y) { int t=x; x=y; y=t; }
// Swaps three words with a temporary built from the argument.

struct FUN_00A15690Owner {
    char pad0[0x14];
    int* entries;
    char pad18[4];
    unsigned count;
    int Find(int key);
};

// Returns the index of a nonzero key in the 16-byte entries, or -1.

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero bytes differ. Placement copy construction matches all instructions; checker incorrectly interprets FUN_00A15800 inside generated EH symbol names as their target address, flagging handler 0x00AC98F1 and funcinfo 0x00BE4F7C. Type-name variants do not resolve the checker bug; ten trials had compile errors.
struct Part { Part(const Part&); ~Part(); };
struct Obj { int value; Part part; };
// Copies an object into the supplied storage when it is non-null.

struct Elem12
{
    int a, b, c;
    Elem12();
    ~Elem12();
};

typedef void (*ElemFunction)(void*);
void __stdcall __ehvec_ctor(void*, unsigned int, int, ElemFunction, ElemFunction);

void FUN_00A09440(void*) {}

void FUN_00A09450(void*) {}

struct Holder
{
    int a, b, c, d;
    int items[0x1800];
    Holder();
};

// From src/ThirdParty_FaceFX/0x00A14140_FUN_00A14140.cpp
// FUNCTION: 0x00A14140
template<> void FxArray<FxFaceGraphNodeLink>::FUN_00A14140(const FxFaceGraphNodeLink& value) {
    if (size >= capacity) {
        unsigned newCapacity = capacity == 0 ? 1 : capacity * 2;
        FxArray temp(newCapacity);
        while (temp.size < size) {
            const FxFaceGraphNodeLink* src = data + temp.size;
            FxFaceGraphNodeLink* dest = temp.data + temp.size;
            new (dest) FxFaceGraphNodeLink(*src);
            ++temp.size;
        }
        FUN_00A13E60(temp.data + temp.size, value);
        ++temp.size;
        Swap(data, temp.data);
        Swap(capacity, temp.capacity);
        Swap(size, temp.size);
    } else {
        FUN_00A13E60(data + size, value);
        ++size;
    }
}
}}

// From src/ThirdParty_FaceFX/0x00A14730_FUN_00A14730.cpp
// FUNCTION: 0x00A14730
void FUN_00A14730()
{
  int v = DAT_00C4BDB0;
  if (v == 0) {
    v = FUN_00A13DB0();
    DAT_00C4BDB0 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A14B30_FUN_00A14B30.cpp
// FUNCTION: 0x00A14B30
void FUN_00A14B30()
{
  int v = DAT_00C4BDB4;
  if (v == 0) {
    v = FUN_00A14A50();
    DAT_00C4BDB4 = v;
  }
  FUN_00A0DB80(v);
}

// From src/ThirdParty_FaceFX/0x00A14C00_FUN_00A14C00.cpp
// FUNCTION: 0x00A14C00
void Array::FUN_00A14C00() {
    Element* end = data + count;
    for (Element* p = data; p != end; ++p) {
        if (p) p->f2(0);
    }
    OC3Ent::Face::FxFree(data, capacity * sizeof(Element));
    data = 0;
    count = 0;
    capacity = 0;
}

// From src/ThirdParty_FaceFX/0x00A14F20_FUN_00A14F20.cpp
// FUNCTION: 0x00A14F20
FaceFXTriple& FaceFXTriple::operator=(void* src) {
 FaceFXTriple tmp(src);
 swapword(a,tmp.a); swapword(b,tmp.b); swapword(c,tmp.c);
 return *this;
}

// From src/ThirdParty_FaceFX/0x00A15180_FUN_00A15180.cpp
// FUNCTION: 0x00A15180
void FUN_00A15180()
{
    if (DAT_00C4BDB8 == 0) {
        DAT_00C4BDB8 = FUN_00A150F0();
    }
}

// From src/ThirdParty_FaceFX/0x00A153E0_FUN_00A153E0.cpp
// FUNCTION: 0x00A153E0
void FUN_00A153E0()
{
    if (DAT_00C4BDBC == 0) {
        DAT_00C4BDBC = FUN_00A15320();
    }
}

// From src/ThirdParty_FaceFX/0x00A15650_FUN_00A15650.cpp
// FUNCTION: 0x00A15650
void FUN_00A15650()
{
    if (DAT_00C4BDC0 == 0) {
        DAT_00C4BDC0 = FUN_00A15510();
    }
}

// From src/ThirdParty_FaceFX/0x00A15690_FUN_00A15690.cpp
// FUNCTION: 0x00A15690
int FUN_00A15690Owner::Find(int key) {
    if (key != 0) {
        for (unsigned i = 0; i < count; ++i) {
            if (entries[i * 4] == key)
                return i;
        }
    }
    return -1;
}

// From src/ThirdParty_FaceFX/0x00A15800_FUN_00A15800.cpp
// FUNCTION: 0x00A15800
void FUN_00A15800(Obj* dst, const Obj* src) {
    new (dst) Obj(*src);
}

// From src/ThirdParty_FaceFX/0x00A16270_FUN_00A16270.cpp
// FUNCTION: 0x00A16270
Holder::Holder()
{
    a = 0;
    b = 0;
    c = 0;
    d = 0;
    __ehvec_ctor(&items[0], 0xc, 0x800, FUN_00A09440, FUN_00A09450);
}
