#include <windows.h>
#include <string.h>

class GFxJpegSupport { public: virtual void vf00(); virtual void* vf04(void*); virtual void vf08(); virtual void vf0C(); virtual int vf10(void*); int FUN_0090CBE0(void*); };
// Creates an intermediate object, processes it if valid, and releases it.

class GMemory { public: static void __stdcall Free(void*); };
struct RefData { int unk0, unk4; volatile LONG unk8; };
struct RefPair { RefData* unk0; RefData* unk4; };
// Releases both reference-counted objects.

struct Ref { int unk0; int unk4; LONG unk8; };
struct Source { Ref* unk0; Ref* unk4; float unk8; int unkC; };
struct Dest { int unk0; Ref* unk4; Ref* unk8; float unkC; int unk10; };
// Copies two reference-counted pointers and associated values.

struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct RCPtr { StringData* p; };
struct Pair { RCPtr* key; void* value; };
struct Entry { int next; StringData* key; int unk8, unkC, unk10; };
struct TableData { int unk0; unsigned mask; Entry entries[1]; };
struct Table { TableData* data; int FUN_0090DC80(const Pair*, unsigned); };
struct HashInput { const unsigned char* text; unsigned len; };
unsigned __stdcall FUN_0090F100(HashInput, unsigned);
__forceinline unsigned Hash(StringData* s) { HashInput h; h.len = s->length & 0x7fffffff; h.text = s->text; return FUN_0090F100(h, 0x1505); }
// Searches a bucket chain for a matching string key.

// From src/ThirdParty_Scaleform/0x0090CBE0_FUN_0090CBE0.cpp
// FUNCTION: 0x0090CBE0
int GFxJpegSupport::FUN_0090CBE0(void* arg) {
void* object = vf04(arg);
int result; if (!object) return 0; if (((bool (__thiscall *)(void*))(*(void***)object)[10])(object)) { result=0; } else { result=vf10(object); } ((void (__thiscall *)(void*, int))(*(void***)object)[0])(object, 1); return result;
}

// From src/ThirdParty_Scaleform/0x0090DA90_FUN_0090DA90.cpp
// FUNCTION: 0x0090DA90
void __fastcall FUN_0090DA90(RefPair* self) {
    RefData* p = self->unk4;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
    p = self->unk0;
    if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0) GMemory::Free(p);
}

// From src/ThirdParty_Scaleform/0x0090DB70_FUN_0090DB70.cpp
// FUNCTION: 0x0090DB70
Dest* __fastcall FUN_0090DB70(Dest* self, void*, Source* source, int value) {
    self->unk0 = value;
    self->unk4 = source->unk0;
    InterlockedExchangeAdd(&self->unk4->unk8, 1);
    self->unk8 = source->unk4;
    InterlockedExchangeAdd(&self->unk8->unk8, 1);
    self->unkC = source->unk8;
    self->unk10 = source->unkC;
    return self;
}

// From src/ThirdParty_Scaleform/0x0090DC80_FUN_0090DC80.cpp
// FUNCTION: 0x0090DC80
int Table::FUN_0090DC80(const Pair* pair, unsigned bucket) {
    unsigned index = bucket;
    Entry* entry = &data->entries[index];
    unsigned mask;
    if (entry->next == -2 || ((mask = data->mask), (Hash(entry->key) & mask) != bucket)) return -1;
    do {
        mask = data->mask;
        if ((Hash(entry->key) & mask) == bucket && strcmp((const char*)entry->key->text, (const char*)pair->key->p->text) == 0) return index;
        index = entry->next;
        if (index == -1) return -1;
        entry = &data->entries[index];
    } while (true);
}
