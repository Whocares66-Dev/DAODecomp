#include <new>
#include <intrin.h>

extern volatile int DAT_00C4BD68;
int FUN_00A10030();
typedef int (__thiscall *Method)(void*);
extern void* __cdecl FUN_00A101C0(int);
extern void* volatile DAT_00C4BD74;
void* FUN_00A10250();
extern volatile int DAT_00C4BD78;
int FUN_00A102E0();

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
extern OC3Ent::Face::FxClass* DAT_00C4BDD4;
OC3Ent::Face::FxClass* FUN_00A17CB0();
OC3Ent::Face::FxObject* __cdecl CreateObject();
// Creates class metadata for FxRefString.

namespace OC3Ent { namespace Face {
struct FxName {
    struct Entry { int value; } *entry;
    static Entry* NullName;
    __forceinline bool Equal(const FxName* other) { if (entry) return entry->value == other->entry->value; entry = NullName; return entry->value == other->entry->value; }
};
}}
struct Record { int unk0; OC3Ent::Face::FxName name; };
struct Table { Record** entries; int unk4; unsigned count; };
extern Table* DAT_00C4BD70;

// Finds the record whose name matches the supplied name.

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

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero bytes differ. Placement copy construction matches all instructions; class-name variants do not change reference errors. NAME: 0x00A7A961 and 0x00B9E940 blank library names cannot identify compiler-generated EH handler and funcinfo; checker rejects both despite identical bytes.
struct FaceFXRefObject;
struct FaceFXRefPtr { FaceFXRefObject* ptr; FaceFXRefPtr(const FaceFXRefPtr&); ~FaceFXRefPtr(); };
struct FaceFXValue { FaceFXRefPtr ptr; float value; };
// Copies a reference and its associated floating-point value into storage.

namespace OC3Ent { namespace Face {
void* __cdecl FxAlloc(unsigned int);
void __cdecl FxFree(void*, unsigned int);
}}
struct FxArrayStorage {
    int* data;
    unsigned capacity;
    unsigned count;
    void FUN_00A10B20(unsigned n);
};
// Grows the array allocation and copies its existing elements.

template<class T> __forceinline void FxSwap(T& a, T& b) { T t=a; a=b; b=t; }
namespace OC3Ent { namespace Face { void* FxAlloc(unsigned); void FxFree(void*, unsigned); } }
struct FxArchive { void* stream; int mode; unsigned GetDword_0x10(); __forceinline bool IsSaving() const { return mode == 4 || mode == 2 || mode == 3; } void FUN_00A0C900(void*, int); };
struct FaceFXObject { void* FUN_00A0E2E0(void*); };
struct FxTicker { FxTicker* FUN_00A0E350(int*); };
template<class T> struct FxArray {
 T* data; unsigned capacity; unsigned size;
 __forceinline FxArray(unsigned n) : data(n == 0 ? 0 : (T*)OC3Ent::Face::FxAlloc(n * sizeof(T))), capacity(n), size(0) {}
 ~FxArray() { OC3Ent::Face::FxFree(data, capacity * sizeof(T)); }
};
// Serializes a four-byte element array through an archive.

namespace OC3Ent {
namespace Face {

class FxLinkFn {
public:
    virtual float vfunction8(int index);
    int pad4[4];            // +0x04..+0x13
    unsigned char* data14;  // +0x14: pointer to 8-byte entries, float at +4
};

}
}

// From src/ThirdParty_FaceFX/0x00A10030_FUN_00A10030.cpp
// FUNCTION: 0x00A10030
OC3Ent::Face::FxClass* fun_00A10030() {
 return new OC3Ent::Face::FxClass("FxRefString", 0, (int)(DAT_00C4BDD4 ? DAT_00C4BDD4 : (DAT_00C4BDD4 = FUN_00A17CB0())), 0x14, CreateObject);
}

// From src/ThirdParty_FaceFX/0x00A100E0_FUN_00A100E0.cpp
// FUNCTION: 0x00A100E0
void FUN_00A100E0()
{
    if (DAT_00C4BD68 == 0) {
        DAT_00C4BD68 = FUN_00A10030();
    }
}

// From src/ThirdParty_FaceFX/0x00A101C0_FUN_00A101C0.cpp
// FUNCTION: 0x00A101C0
Record* FUN_00A101C0(const OC3Ent::Face::FxName* name)
{
    if (DAT_00C4BD70) {
        unsigned count = DAT_00C4BD70->count;
        for (unsigned i = 0; i < count; ++i) {
            OC3Ent::Face::FxName* current = &DAT_00C4BD70->entries[i]->name;
            if (current->Equal(name))
                return DAT_00C4BD70->entries[i];
        }
    }
    return 0;
}

// From src/ThirdParty_FaceFX/0x00A10230_FUN_00A10230.cpp
// FUNCTION: 0x00A10230
int __cdecl FUN_00A10230(int value)
{
    void* object = FUN_00A101C0(value);
    if (object)
        return (*(Method**)object)[8](object);
    return -1;
}

// From src/ThirdParty_FaceFX/0x00A10640_FUN_00A10640.cpp
// FUNCTION: 0x00A10640
FxLinkFn* FxOneClampLinkFn_Create()
{
    return new FxLinkFn("FxOneClampLinkFn", 0, GetDesc(), 0x3c, Stub_ReturnZero);
}

// From src/ThirdParty_FaceFX/0x00A10880_FUN_00A10880.cpp
// FUNCTION: 0x00A10880
void FUN_00A10880(FaceFXValue* dst, const FaceFXValue* src) {
    new (dst) FaceFXValue(*src);
}

// From src/ThirdParty_FaceFX/0x00A10B20_FUN_00A10B20.cpp
// FUNCTION: 0x00A10B20
void FxArrayStorage::FUN_00A10B20(unsigned n) {
    if (n > capacity) {
        FxArrayStorage temp;
        int*& p = temp.data;
        if (!n) p = 0;
        else p = (int*)OC3Ent::Face::FxAlloc(n * 4);
        unsigned& i = temp.count;
        i = 0;
        for (; i < count; ++i) {
            int* dest = (int*)((char*)p + i * 4);
            if (dest) *dest = data[i];
        }
        int* old = data;
        data = p;
        unsigned oldCapacity = capacity;
        capacity = n;
        _ReadWriteBarrier();
        count = i;
        OC3Ent::Face::FxFree(old, oldCapacity * 4);
    }
}

// From src/ThirdParty_FaceFX/0x00A10B90_FUN_00A10B90.cpp
// FUNCTION: 0x00A10B90
FxArchive* __fastcall FUN_00A10B90(FxArray<int>* self, void*, FxArchive* archive) {
 if (archive->GetDword_0x10() < 0x6a4 && (archive->mode == 0 || archive->mode == 1)) {
  int version = 0;
  ((FaceFXObject*)archive)->FUN_00A0E2E0(&version);
 }
 unsigned count = self->size;
 ((FxTicker*)archive)->FUN_00A0E350((int*)&count);
 if (archive->IsSaving()) {
  archive->FUN_00A0C900(self->data, count);
  return archive;
 }
 {
  FxArray<int> temp(count);
  archive->FUN_00A0C900(temp.data, count);
  FxSwap(self->data, temp.data);
  FxSwap(self->capacity, temp.capacity);
  self->size = count;
 }
 return archive;
}

// From src/ThirdParty_FaceFX/0x00A10D80_FUN_00A10D80.cpp
// FUNCTION: 0x00A10D80
float OC3Ent::Face::FxLinkFn::vfunction8(int index)
{
    return *(float*)(data14 + 4 + index * 8);
}

// From src/ThirdParty_FaceFX/0x00A10E10_FUN_00A10E10.cpp
// FUNCTION: 0x00A10E10
void FUN_00A10E10()
{
    if (DAT_00C4BD74 == 0) {
        DAT_00C4BD74 = FUN_00A10250();
    }
}

// From src/ThirdParty_FaceFX/0x00A10ED0_FUN_00A10ED0.cpp
// FUNCTION: 0x00A10ED0
void FUN_00A10ED0()
{
    if (DAT_00C4BD78 == 0) {
        DAT_00C4BD78 = FUN_00A102E0();
    }
}
