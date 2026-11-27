#include "OC3Ent/Face/FxString.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <new>
#include "Stub.h"
#include "OC3Ent/Face/FxString.h"

extern const char DAT_00B5728C[];

struct Node { void* unk0; unsigned unk4; char unk8, unk9; char padA[2]; Node* unkC; };
struct State { void* unk0; char unk4; char pad5[3]; Node* unk8; };
extern unsigned char DAT_00C3FC54;
extern State DAT_00C3FC68[];
void __fastcall FUN_00A084F0(State* state);

// Clears each of the sixteen FaceFX states when the subsystem is initialized.

namespace OC3Ent { namespace Face {

struct FxRefObject {
    virtual ~FxRefObject();
    unsigned refCount;
};
struct FxRefString : FxRefObject {
    FxString string;
};
struct FxName {
    mutable FxRefString** name;
    static const FxName NullName;
    bool FUN_00A08FE0(const char* text) const;
};
} }
bool __cdecl FUN_00A08DE0(unsigned int* value, const char* text);
// Compares this interned name with text, initializing an unset name to the shared null entry.

struct Entry { unsigned int value[3]; unsigned int result; };
struct Bucket { Entry* entries; unsigned int unk4; unsigned int count; };
struct Context { int unk0[3]; unsigned int hits; Bucket buckets[4096]; };
bool __cdecl FUN_00A08DE0(unsigned int*, const char*);
// Hashes a string and looks up its associated value.

struct Obj {
    int unk0, unk4, unk8, unkC;
    Obj(const Obj& other) { FUN_00A08C90(&other); unkC = other.unkC; }
    ~Obj();
    void FUN_00A08C90(const Obj*);
};
// Constructs a copy in the supplied storage when it is non-null.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct FxString {
 char* data; unsigned capacity, length, unkC;
 __forceinline void assign(const unsigned* r) {
  if (this != (const FxString*)(r - 2)) {
   unsigned n; char* p;
   if (!*r) { n = 0; p = 0; } else { n = *r + 1; if (!n) p = 0; else p = (char*)OC3Ent::Face::FxAlloc(n); }
   memcpy(p, *(char**)(r - 2), *r);
   unsigned len = *r;
   if (len) p[len] = 0;
   char* old = data; (char* volatile&)data = p;
   unsigned oldCapacity = (volatile unsigned&)capacity; capacity = n; ((unsigned*)r)[-4] = len;
   OC3Ent::Face::FxFree(old, oldCapacity);
   unkC = r[1];
  }
 }
 __forceinline void destroy() { OC3Ent::Face::FxFree(data, capacity); data = 0; length = 0; capacity = 0; }
};
struct FxArray { FxString* data; unsigned unk4, size; void FUN_00A09160(unsigned); };
// Removes the indexed string and shifts subsequent strings down.

void FUN_00A1AB10(void*, void*);
namespace OC3Ent { namespace Face { void FxFree(void*, unsigned); } }

// Clears the face buffer after releasing its allocated ranges.

namespace OC3Ent { namespace Face { void* __cdecl FxAlloc(unsigned); void __cdecl FxFree(void*, unsigned); } }
struct FxValue { virtual Stub* getType(); virtual void unused(); virtual void destroy(int); int refs; char* text; unsigned capacity; unsigned length; };
struct FxEntry { FxValue* value; };
struct FUN_00A08C30_this { void Remove(int*); };
struct FxTable { bool FUN_00A09390(const char*); };
extern FUN_00A08C30_this* DAT_00C3FD28;
extern FxTable DAT_00C3FD30;
struct FUN_00A099C0_this { FxEntry* entry; FUN_00A099C0_this& FUN_00A099C0(const FUN_00A099C0_this&); };
// Assigns a shared string entry and releases the previous entry.

struct Elem { int a, b, c; ~Elem(); };
class FxArrOwner {
public:
    int pad0[4];
    Elem elements[4096];
    ~FxArrOwner();
};
void FUN_00A09850();
// Destroys the 4096-element array after calling FUN_00A09850.

// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): COMPILER: placement new matches all 74 bytes, but checker rejects compiler-generated EH handler at 0x00AC98F1 and funcinfo at 0x00BE4F7C because address-library names are empty; these generated symbols cannot be renamed in C++.
namespace OC3Ent { namespace Face { class FxAnimGroup { public: FxAnimGroup(); }; } }
// Constructs an animation group at the supplied address.

// From src/ThirdParty_FaceFX/0x00A09100_FUN_00A09100.cpp
// FUNCTION: 0x00A09100
void fun_00a09100(void* storage, const Obj* src) {
    new (storage) Obj(*src);
}

// From src/ThirdParty_FaceFX/0x00A09160_FUN_00A09160.cpp
// FUNCTION: 0x00A09160
void FxArray::FUN_00A09160(unsigned index) {
 FxString* p = data + index;
 if (p != data + size - 1) {
  FxString* next = p;
  do { p->assign(&(next+1)->length); ++p; ++next; } while (p != data + size - 1);
 }
 --size;
 FxString* last = data + size;
 if (last) last->destroy();
 last = data + size;
 *last = FxString();
}

// From src/ThirdParty_FaceFX/0x00A09440_FUN_00A09440.cpp
// FUNCTION: 0x00A09440
void __fastcall FUN_00A09440(int *p)
{
	p[0] = 0;
	p[1] = 0;
	p[2] = 0;
}

// From src/ThirdParty_FaceFX/0x00A09D00_FUN_00A09D00.cpp
// FUNCTION: 0x00A09D00
FxArrOwner::~FxArrOwner() { FUN_00A09850(); }
