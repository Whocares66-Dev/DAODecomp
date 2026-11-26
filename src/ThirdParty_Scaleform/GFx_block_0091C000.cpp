#include "GFxResource.h"  // verified class header (tools/adopt.py)
#include "gfx/GRefCount.h"
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GFxResourceData/DataInterface.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <windows.h>

struct HashText { unsigned hash; int unk4, unk8; unsigned char text[1]; };
struct HashEntry { HashText* value; };
struct HashKey { HashEntry* entry; };
struct Pair { HashEntry* key; int* value; };
struct HashTable;
struct Result { HashTable* owner; unsigned index; __forceinline bool IsEnd() const; __forceinline int& Value() const; };
struct HashTable {
    struct Entry { int unk0, unk4, value; };
    struct Data { unsigned unk0, mask; Entry entries[1]; };
    Data* unk0;
    Result* FUN_00919010(Result*, HashKey*);
    void FUN_0091B2F0(void*, unsigned);
    void FUN_0091D190(HashEntry*, int*);
};
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
__forceinline unsigned Hash(const unsigned char* text, unsigned length) { return FUN_0090F100(text, length, 0x1505); }
__forceinline bool Result::IsEnd() const { return !owner || !owner->unk0 || index > owner->unk0->mask; }
__forceinline int& Result::Value() const { return owner->unk0->entries[index].value; }
__forceinline void Insert(HashTable* table, Pair* pair, HashEntry* key, int* value, const unsigned char* text, unsigned length) {
    pair->key = key; pair->value = value;
    unsigned hash = Hash(text, length);
    table->FUN_0091B2F0(pair, hash);
}
// Updates an existing entry or inserts the key and value using its hash.

struct ResEntry {
    GFxResource* res;
    int extra;
    ResEntry() : res(0) {}
    __forceinline const ResEntry& Empty() { res = 0; extra = 0; return *this; }
    ~ResEntry() throw() { if (res) res->Release(); }
    ResEntry& operator=(const ResEntry& other) throw() {
        if (other.res) reinterpret_cast<GFxResource*>(other.res)->AddRef();
        if (res) res->Release();
        res = other.res;
        extra = other.extra;
        return *this;
    }
};
struct FUN_0091D7F0_Object {
    volatile unsigned count;
    ResEntry* entries;
    GLock lock;
    void FUN_0091D7F0(ResEntry* out, unsigned index);
};
// Copies a resource entry under the lock, or an empty entry if the index is out of range.

__forceinline void releaseEntries(int*& p, unsigned count) {
    do {
        if (*p) ((GFxResource*)*p)->Release();
        p += 2;
    } while (--count);
}
// Releases resources in an allocated array, then frees the array.

struct Entry { GFxResource* resource; unsigned value; };
struct State { volatile unsigned count; Entry* volatile entries; GLock lock; };
// Grows the resource array and assigns one entry.

struct RefEntry;
typedef void (__fastcall *ReleaseFn)(RefEntry*, int);
struct RefVTable { void* unk0; ReleaseFn release; };
struct RefEntry { int unk0; int unk4; RefVTable* unk8; };
// Releases eight references and destroys the reference-counted base.

struct RefData { int pad[16]; void FUN_0090F6E0(char* p); };
bool __cdecl FUN_0090C600(RefData* self);
void __fastcall FUN_0090FC30(RefData** self);
struct Holder { int pad[8]; char* p; };
struct Arg { int pad[7]; Holder* h; };
struct Outer { int pad[16]; RefData ref; void FUN_0091DCE0(Arg* arg); };

void __cdecl FUN_0090C580(int, int);
struct Callback {
    virtual void unk00();
    virtual void invoke(int, int);
};
struct Data { int pad[5]; Callback* unk14; };
// Dispatches to the callback if present, otherwise calls the fallback.

class GFxImageFileResourceCreator : public GFxResourceData::DataInterface {
public:
    typedef GFxResourceData::DataHandle DataHandle;
    virtual bool CreateResource(DataHandle, GFxResourceBindData*, GFxLoadStates*) const;
    typedef GFxResourceData::DataHandle DataHandle;
};
struct GFxResourceDataValue {
    GFxResourceData::DataInterface* interfacePtr;
    void* key;
};
__forceinline GFxImageFileResourceCreator* GetCreator() {
    static GFxImageFileResourceCreator DAT_00C3FAF0;
    return &DAT_00C3FAF0;
}
// Initializes resource data with the shared image file creator and its key.

// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): 0 bytes differ; checker incorrectly reads FUN_00917220 in the already-matched callee class name as its target address instead of FUN_00917640. NAME: 0x00917640 empty library name cannot be checked correctly because the accepted declaration FUN_00917220::FUN_00917640 triggers the placeholder address regex on the class first.
struct FUN_00917220 { unsigned char* current; unsigned remaining; void* FUN_00917640(unsigned); };
__forceinline void* alloc(FUN_00917220* pool, unsigned size) { size = (size + 3) & ~3; if (size <= pool->remaining) { void* p = pool->current; pool->current += size; pool->remaining -= size; return p; } return pool->FUN_00917640(size); }
struct FUN_009362F0_State { void* data; unsigned count; unsigned state; void Clear(); };
struct FUN_0091E860_Context { char pad[0x28]; char* arena; FUN_009362F0_State* FUN_0091E860(FUN_009362F0_State*, FUN_009362F0_State*); };
// Copies the state buffer into arena storage and clears the source.

// From src/ThirdParty_Scaleform/0x0091D190_FUN_0091D190.cpp
// FUNCTION: 0x0091D190
void HashTable::FUN_0091D190(HashEntry* key, int* value) {
    HashEntry* original = key;
    union { Result result; Pair pair; };
    *(HashEntry* volatile*)&key = original;
    FUN_00919010(&result, (HashKey*)&key);
    if (!result.IsEnd()) {
        result.Value() = *value;
        return;
    }
    Insert(this, &pair, original, value, original->value->text, original->value->hash & 0x7fffffff);
}

// From src/ThirdParty_Scaleform/0x0091D7F0_FUN_0091D7F0.cpp
// FUNCTION: 0x0091D7F0
void FUN_0091D7F0_Object::FUN_0091D7F0(ResEntry* out, unsigned index) {
    lock.Lock();
    *out = index < count ? entries[index] : ResEntry().Empty();
    lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x0091D880_FUN_0091D880.cpp
// FUNCTION: 0x0091D880
void __fastcall FUN_0091D880(int* a, int) {
    if (((volatile int*)a)[1]) {
        unsigned count = a[0];
        int* p = (int*)a[1];
        if (count > 0) releaseEntries(p, count);
        GMemory::Free((void*)a[1]);
        a[1] = 0;
    }
}

// From src/ThirdParty_Scaleform/0x0091D8C0_FUN_0091D8C0.cpp
// FUNCTION: 0x0091D8C0
void __fastcall FUN_0091D8C0(State* self, void*, unsigned index, const Entry* value) {
 self->lock.Lock();
 unsigned n = (index + 16) & ~15U;
 if (n > self->count) {
  if (!self->entries) {
   self->entries = (Entry*)GMemory::Alloc(n * sizeof(Entry));
   Entry* p = self->entries;
   for (unsigned i=0; i<n; ++i, ++p) if (p) { p->resource=0; p->value=0; }
  } else {
   Entry* a = (Entry*)GMemory::Alloc(n * sizeof(Entry));
   unsigned i=0;
   Entry* p = a;
   for (unsigned i=0; i<n; ++i, ++p) if (p) { p->resource=0; p->value=0; }
   if (self->count > 0) {
   do {
    Entry* old = &self->entries[i];
    if (old->resource) reinterpret_cast<GFxResource*>(old->resource)->AddRef();
    if (a[i].resource) a[i].resource->Release();
    a[i].resource=old->resource; a[i].value=old->value;
    ++i;
   } while (i<self->count);
   n=(volatile unsigned&)n;
   }
   unsigned oldCount=self->count;
   p=self->entries;
   for (unsigned i=0; i<oldCount; ++i, ++p) if (p->resource) p->resource->Release();
   GMemory::Free(self->entries);
   self->entries=a;
  }
  self->count=n;
 }
 Entry* p=&self->entries[index];
 if (value->resource) reinterpret_cast<GFxResource*>(value->resource)->AddRef();
 if (p->resource) p->resource->Release();
 p->resource=value->resource; p->value=value->value;
 self->lock.Unlock();
}

// From src/ThirdParty_Scaleform/0x0091DC20_FUN_0091DC20.cpp
// FUNCTION: 0x0091DC20
void __fastcall FUN_0091DC20(GRefCountBaseImpl* self) {
    RefEntry** p = (RefEntry**)((char*)self + 0x10);
    { RefEntry* entry = p[7]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[6]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[5]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[4]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[3]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[2]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[1]; if (entry) entry->unk8->release(entry, 0); }
    { RefEntry* entry = p[0]; if (entry) entry->unk8->release(entry, 0); }
    self->GRefCountBaseImpl::~GRefCountBaseImpl();
}

// From src/ThirdParty_Scaleform/0x0091DCE0_FUN_0091DCE0.cpp
// FUNCTION: 0x0091DCE0
void Outer::FUN_0091DCE0(Arg* arg) {
    ref.FUN_0090F6E0(arg->h->p + 0xc);
    if (!FUN_0090C600(&ref)) FUN_0090FC30((RefData**)&ref);
}

// From src/ThirdParty_Scaleform/0x0091DDC0_FUN_0091DDC0.cpp
// FUNCTION: 0x0091DDC0
void __fastcall FUN_0091DDC0(Data** object, void*, int a, int b) {
    Callback* p = object[4]->unk14;
    if (!p) FUN_0090C580(a, b);
    else p->invoke(a, b);
}

// From src/ThirdParty_Scaleform/0x0091E460_FUN_0091E460.cpp
// FUNCTION: 0x0091E460
void FUN_0091E460(GFxResourceDataValue* out, void* key) {
    GFxImageFileResourceCreator* creator = GetCreator();
    ((GFxResourceData::DataInterface*)(void*)creator)->AddRef(key);
    out->key = key;
    out->interfacePtr = creator;
}

// From src/ThirdParty_Scaleform/0x0091E860_FUN_0091E860.cpp
// FUNCTION: 0x0091E860
FUN_009362F0_State* FUN_0091E860_Context::FUN_0091E860(FUN_009362F0_State* out, FUN_009362F0_State* src) {
    unsigned n = src->count;
    out->data = 0;
    out->count = 0;
    if (n) {
        FUN_00917220* pool = (FUN_00917220*)(arena + 0x10);
        unsigned bytes = n * 4;
        void* p = alloc(pool, bytes);
        out->data = p;
        if (p) { memcpy(p, src->data, bytes); out->count = src->count; }
        src->Clear();
    }
    return out;
}

// From src/ThirdParty_Scaleform/0x0091ECC0_FUN_0091ECC0.cpp
// FUNCTION: 0x0091ECC0
void __fastcall FUN_0091ECC0(char* self, void*, char* entry)
{
    *(int*)(entry + 0x14) = *(int*)(self + 0x2bc);
    ++*(int*)(self + 0x2bc);
    if (!*(char**)(self + 0x2d0))
        *(char**)(self + 0x2d0) = entry;
    char* list = *(char**)(self + 0x28) + 0xa0;
    if (!*(char**)(list + 8)) InterlockedExchange((LONG*)(list + 8), (LONG)entry);
    else InterlockedExchange((LONG*)(*(char**)(list + 0xc) + 0x18), (LONG)entry);
    *(char**)(list + 0xc) = entry;
    ++*(int*)(self + 0x2c0);
}
