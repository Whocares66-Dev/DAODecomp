#include <intrin.h>
#include <string.h>

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): Score 8, zero byte differences; compiler-generated EH handler and funcinfo at 0x00AC98F1 and 0x00BE4F7C incorrectly fail name checks because names_agree extracts FUN_00A18740 from their generated symbols and compares it to the metadata address. Placement delete declaration generated the exact EH frame. Checker bug prevents MATCH.
namespace OC3Ent { namespace Face { class FxNamedObject { public: FxNamedObject(const FxNamedObject&); }; class FxBone : public FxNamedObject { public: FxBone(const FxBone&); }; }}
inline void* operator new(unsigned, void* p) { return p; }
void operator delete(void*, void*);
struct Wrapper { unsigned tag; OC3Ent::Face::FxBone bone; };
// Copies a wrapper and its embedded bone into supplied storage.

namespace OC3Ent { namespace Face { void* FxAlloc(unsigned); void FxFree(void*, unsigned); } }
struct FxTarget { char data[0x58]; };
struct FaceFXObject { int unk0; int mode; char pad[8]; unsigned GetDword_0x10(); void* FUN_00A0E2E0(void*); void* FUN_00A0E350(unsigned*); };
void FUN_00A192E0(FaceFXObject*, FxTarget*);
void FUN_00A193F0_Construct(void*);
void FUN_00A19440(FxTarget*, FxTarget*);
struct Array { FxTarget* data; unsigned capacity; unsigned size; FaceFXObject* FUN_00A19710(FaceFXObject*); };
struct Temp { FxTarget* data; unsigned count; unsigned size; __forceinline Temp(unsigned n) { if(n==0) data=0; else data=(FxTarget*)OC3Ent::Face::FxAlloc(n*0x58); count=n; size=0; } ~Temp() { FUN_00A19440(data, data + size); OC3Ent::Face::FxFree(data, count * 0x58); } };
__forceinline bool Saving(FaceFXObject* a) {if(a->mode==4) return true; if(a->mode==2) return true; if(a->mode==3) return true; return false;}
template<class T> __forceinline T Exchange(T& destination,T value) { T previous=destination; destination=value; return previous; }
// Serializes the target array through an archive.

class GraphicsDriver {
public:
    bool FUN_00A08FE0(const char*);
};
class Stub {
public:
    virtual Stub* Get();
    GraphicsDriver* ReturnThis();
};
struct Entry { int value; const char* name; int unk8; };
extern Entry DAT_00B57BF0[9];
struct NameEntry { const char* name; int unk4; int unk8; };
extern NameEntry DAT_00B57BF4[9];

// Finds the registered type corresponding to an object's type name.

// Counts non-zero fields among four ints of each of 512 records (stride 0x30) starting at this+0x24.
// Stand-in class: the record table at +0x24 is 0x200 entries of 0x30 bytes.

class FaceFXRecordTable {
public:
    int CountNonZero() const;
};

struct FxBuf { void* ptr; int capacity; int unk10; };
struct FxData { int unk00; int count; FxBuf buf; };
struct FxTicker { FxTicker* FUN_00A0E350(int arg); };
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }
void FUN_00A118E0(FxTicker* a, void* b);

bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
struct FxEntry { unsigned int value[4]; };
struct FxBucket { FxEntry* entries; unsigned int unk4; unsigned int count; };
struct FxTable { char pad0[12]; unsigned int count; FxBucket buckets[2048]; };
// Searches a hashed bucket for a matching string and increments the match count.

struct FaceArray { int* data; int count; int capacity; void Release(); };
void FUN_00a1ab80(int* begin, int* end);
namespace OC3Ent { namespace Face { void FxFree(void* data, int bytes); } }
// Releases the active FaceFX array storage and resets its fields.

namespace OC3Ent { namespace Face {
class FxName { public: unsigned unk0; ~FxName(); };
void FxFree(void*, unsigned);
} }
void __fastcall FUN_00A140E0(void*);
void FUN_00A1AB80(int, int);
struct FxArray20 {
    char* data; unsigned capacity, size;
    ~FxArray20() {
        FUN_00A1AB80((int)data, (int)(data + size * 20));
        OC3Ent::Face::FxFree(data, capacity * 20);
        data = 0; size = 0; capacity = 0;
    }
};
struct FxArray32 {
    unsigned unk0[3];
    ~FxArray32() { FUN_00A140E0(this); }
};
// The owning 72-byte type has no established name; retain its destructor address.
struct FUN_00A1B4A0_ {
    unsigned unk0;
    OC3Ent::Face::FxName unk4;
    unsigned unk8[10];
    FxArray20 unk30;
    FxArray32 unk3C;
    ~FUN_00A1B4A0_();
};
// Destroys the two member arrays, then releases the name at +4.

struct FaceFXRefPtr {
    void* ptr;
    FaceFXRefPtr(const FaceFXRefPtr&);
    ~FaceFXRefPtr();
};
struct FxPart30 {
    int unk0, unk4, unk8;
    FxPart30(const FxPart30&);
    ~FxPart30();
};
struct FxPart3C {
    FxPart3C(const FxPart3C&);
};
struct FxObject {
    int unk0;
    FaceFXRefPtr unk4;
    float unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    int unk24, unk28, unk2C;
    FxPart30 unk30;
    FxPart3C unk3C;
    FxObject(const FxObject&);
};
// Copies an object and its owned members.

// Destructor: runs the base-part call FUN_00A1B690 on this, then the compiler destroys the
// 0x800-element array of 12-byte elements at +0x10 (__ehvec_dtor).

struct FxArrElem {
    int a, b, c;
    ~FxArrElem();
};

struct FxArrOwner {
    char pad0[0x10];
    FxArrElem elems[0x800];
    void FUN_00A1B690();
    ~FxArrOwner();
};

struct FxItem { int pad[18]; };
struct FxArray { FxItem* data; int count; int capacity; };
void __fastcall FUN_00A1B4A0(FxItem*);
namespace OC3Ent { namespace Face { struct Face { static void FxFree(void*, int); }; } }

struct First { int a,b,c; First() : a(0),b(0),c(0) {} ~First(); };
struct Elem12 { int a,b,c; Elem12(); ~Elem12(); };
struct FUN_00A1BE10_Type {
 First first; int d,e,f,g; Elem12 items[0x800];
 FUN_00A1BE10_Type();
};
// Initializes the fields and constructs an array of 2048 elements.

// From src/ThirdParty_FaceFX/0x00A18740_FUN_00A18740.cpp
// FUNCTION: 0x00A18740
void FUN_00A18740(Wrapper* dst, const Wrapper* src) {
    new (dst) Wrapper(*src);
}

// From src/ThirdParty_FaceFX/0x00A19710_FUN_00A19710.cpp
// FUNCTION: 0x00A19710
FaceFXObject* Array::FUN_00A19710(FaceFXObject* archive) {
 Array* self = this;

 if (archive->GetDword_0x10() < 0x6a4 && (archive->mode == 0 || archive->mode == 1)) { unsigned version = 0; archive->FUN_00A0E2E0(&version); }
 unsigned count = self->size;
 archive->FUN_00A0E350(&count);
 if (Saving(archive)) {
  for (unsigned i=0; i<count; ++i) FUN_00A192E0(archive, self->data+i);
  return archive;
 } else {
  unsigned capacity=count; Temp tmp(capacity);
  for (unsigned i=0; i<count; ++i) { FUN_00A193F0_Construct(tmp.data+i); FUN_00A192E0(archive,tmp.data+i); }
  tmp.data=Exchange(self->data,tmp.data);
  tmp.count=Exchange(self->capacity,capacity);
  tmp.size=Exchange(self->size,count);
 }
 return archive;
}

// From src/ThirdParty_FaceFX/0x00A19AC0_FUN_00A19AC0.cpp
// FUNCTION: 0x00A19AC0
int __stdcall FUN_00A19AC0(Stub* object)
{
    GraphicsDriver* type = object->Get()->ReturnThis();
    int i = 0;
    NameEntry* entry = DAT_00B57BF4;
    do {
        if (type->FUN_00A08FE0(entry->name))
            return DAT_00B57BF0[i].value;
        ++entry;
        ++i;
    } while ((int)entry < (int)(DAT_00B57BF4 + 9));
    return -1;
}

// From src/ThirdParty_FaceFX/0x00A19B20_FUN_00A19B20.cpp
// FUNCTION: 0x00A19B20
int FaceFXRecordTable::CountNonZero() const
{
    int count = 0;
    const int* p = (const int*)((const char*)this + 0x24);
    int n = 0x200;
    do {
        if (p[-3] != 0) count++;
        if (p[0] != 0) count++;
        if (p[3] != 0) count++;
        if (p[6] != 0) count++;
        p += 0xc;
        n--;
    } while (n != 0);
    return count;
}

// From src/ThirdParty_FaceFX/0x00A1A880_FUN_00A1A880.cpp
// FUNCTION: 0x00A1A880
FxTicker* FUN_00A1A880(FxTicker* self, FxData* data) {
    int count = data->count;
    FUN_00A118E0(self->FUN_00A0E350((int)data)->FUN_00A0E350((int)&count), &data->buf);
    data->count = count;
    if (count == 0) {
        FxBuf* b = &data->buf;
        void* oldData = b->ptr;
        b->ptr = 0;
        _ReadWriteBarrier();
        int cap = b->capacity;
        b->capacity = 0;
        b->unk10 = 0;
        OC3Ent::Face::FxFree(oldData, cap * 4);
    }
    return self;
}

// From src/ThirdParty_FaceFX/0x00A1A9C0_FUN_00A1A9C0.cpp
// FUNCTION: 0x00A1A9C0
bool __fastcall FUN_00A1A9C0(FxTable* table, void*, const char* text)
{
    unsigned int hash = 0x1505;
    unsigned int length = strlen(text);
    for (unsigned int i = 0; i < length; ++i)
        hash = hash * 33 + text[i];
    FxBucket* bucket = &table->buckets[hash & 0x7ff];
    FxEntry* entry = bucket->entries;
    FxEntry* end = entry + bucket->count;
    for (; entry != end; ++entry) {
        if (FUN_00A08DE0(entry->value, text)) {
            ++table->count;
            return true;
        }
    }
    return false;
}

// From src/ThirdParty_FaceFX/0x00A1B250_FUN_00A1B250.cpp
// FUNCTION: 0x00A1B250
void FaceArray::Release() {
    FUN_00a1ab80(data, data + capacity * 5);
    OC3Ent::Face::FxFree(data, count * 20);
    data = 0;
    capacity = 0;
    count = 0;
}

// From src/ThirdParty_FaceFX/0x00A1B4A0_FUN_00A1B4A0.cpp
// FUNCTION: 0x00A1B4A0
FUN_00A1B4A0_::~FUN_00A1B4A0_() {}

// From src/ThirdParty_FaceFX/0x00A1B720_FUN_00A1B720.cpp
// FUNCTION: 0x00A1B720
FxObject::FxObject(const FxObject& other)
    : unk0(other.unk0), unk4(other.unk4), unk8(other.unk8), unkC(other.unkC),
      unk10(other.unk10), unk14(other.unk14), unk18(other.unk18), unk1C(other.unk1C),
      unk20(other.unk20), unk24(other.unk24), unk28(other.unk28), unk2C(other.unk2C),
      unk30(other.unk30), unk3C(other.unk3C) {}

// From src/ThirdParty_FaceFX/0x00A1B900_FUN_00A1B900.cpp
// FUNCTION: 0x00A1B900
FxArrOwner::~FxArrOwner() {
    FUN_00A1B690();
}

// From src/ThirdParty_FaceFX/0x00A1BA10_FUN_00A1BA10.cpp
// FUNCTION: 0x00A1BA10
void __fastcall FUN_00A1BA10(FxArray* self) {
    FxItem* p = self->data;
    FxItem* end = p + self->capacity;
    while (p != end) {
        if (p) FUN_00A1B4A0(p);
        p = (FxItem*)((char*)p + 0x48);
    }
    OC3Ent::Face::Face::FxFree(self->data, self->count * 0x48);
    self->data = 0;
    self->capacity = 0;
    self->count = 0;
}

// From src/ThirdParty_FaceFX/0x00A1BE10_FUN_00A1BE10.cpp
// FUNCTION: 0x00A1BE10
FUN_00A1BE10_Type::FUN_00A1BE10_Type() : d(0),e(0),f(0),g(0) {}
