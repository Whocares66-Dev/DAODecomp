#include "gfx/GMemory.h"
#include "GRenderer/EventHandler.h"  // verified class header (tools/adopt.py)
#include "gfx/GAtomic.h"

struct Handler {
    virtual void f00();
    virtual void f04();
    virtual void f08();
    virtual void f0C();
    virtual void f10();
    virtual void f14();
    virtual void f18();
    virtual void f1C();
    virtual void f20();
    virtual void f24();
    virtual void f28();
    virtual void f2C();
    virtual void f30();
    virtual void f34();
    virtual void f38();
    virtual void f3C();
    virtual void f40(void*, int);
    virtual void f44();
    virtual void f48();
    virtual void f4C();
    virtual void f50();
    virtual void f54();
    virtual void f58();
    virtual void f5C();
    virtual void f60();
    virtual void f64();
    virtual void f68();
    virtual void f6C();
    virtual void f70();
    virtual void f74();
    virtual void f78();
    virtual void f7C();
    virtual void f80(void*);
};

struct Pair {
    Handler* pointer;
    unsigned value;

    __forceinline void Clear() {
        pointer = 0;
        value = 0;
    }
};

struct Array {
    void* data;
    unsigned size;
    unsigned capacityAndFlags;

    __forceinline void Clear() {
        unsigned flags = capacityAndFlags;
        unsigned mode = flags >> 30;
        size = 0;
        bool hasCapacity = (flags & 0x3fffffff) > 0;
        bool highBit = (mode >> 1) & 1 ? true : false;
        if (mode == 0 || ((!highBit || !hasCapacity) && (mode & 1) == 0)) {
            capacityAndFlags = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
        if (data) GMemory::Free(data);
    }
};

struct Bucket {
    int next;
    unsigned key[2];
    unsigned value[4];
};

struct Table {
    unsigned count;
    unsigned mask;
    Bucket entries[1];
};

struct Entry {
    Table* table;
    Array unk4;
    Array unk10;
    Pair unk1C;
};

struct Node;
struct Link {
    Node* previous;
    Node* next;
};
struct Node : Link {
    Entry* entry;
};

struct Object;
void __fastcall FUN_009DEF50(Object*);

struct ListOwner {
    Handler* unk0;
    unsigned pad4[2];
    unsigned unkC[2];
    bool unk14;
    char pad15[0x1b];
    Link list;
};

// Releases each list entry's arrays and hash table, then cleans up the owner.

struct Obj;
struct Node;
struct Guard { char pad0[6]; unsigned char unk6; char pad7[5]; Node* unkC; unsigned short unk10; char pad12[10]; };
struct Owner { bool Move(Guard*, Node*); };
struct Holder;
struct Data { char pad0[16]; Guard* unk10; unsigned unk14; char pad18[13]; char unk25; };
struct Input { char pad0[8]; Data* unk8; Holder* unkC; };
struct RefData { char pad0[20]; Obj* unk14; };
struct Ref { RefData* unk0; };
struct Holder { char pad0[0x38]; Owner owner; void Set(Obj*); unsigned FUN_00972670(unsigned); bool FUN_00975020(Input*, Ref*, float); };
// Sets the object and processes each associated guard.

struct Buffer;
void __fastcall FUN_00972AB0(Buffer*);
void __fastcall FUN_00972B60(unsigned*);
void __fastcall FUN_009759F0(void*);
void __fastcall FUN_00933BA0(void*);
void __fastcall FUN_0099E960(void*);
struct FUN_009D0C90 { void Dispose(); };
void __fastcall FUN_009DFED0(void*);

namespace GFxFontResource { struct DisposeHandler { virtual ~DisposeHandler(); virtual void f(); }; }

inline GFxFontResource::DisposeHandler::~DisposeHandler() {}
// Cleans up owned resources and resets the handler base vtables.

// From src/ThirdParty_Scaleform/0x00974E70_FUN_00974E70.cpp
// FUNCTION: 0x00974E70
void __fastcall FUN_00974E70(ListOwner* self) {
    Node* node = self->list.next;
    if (node != &self->list) do {
        Entry* entry = node->entry;
        if (entry) {
            if (entry->unk1C.pointer)
                entry->unk1C.pointer->f40(&entry->unk1C, 3);
            entry->unk1C.Clear();
            entry->unk10.Clear();
            entry->unk4.Clear();
            if (entry->table) {
                unsigned mask = entry->table->mask;
                for (unsigned i = 0; i <= mask; ++i) {
                    Bucket& bucket = entry->table->entries[i];
                    if (bucket.next != -2)
                        bucket.next = -2;
                }
                GMemory::Free(entry->table);
                entry->table = 0;
            }
            GMemory::Free(entry);
        }
        node->entry = 0;
        node = node->next;
    } while (node != &self->list);
    FUN_009DEF50(reinterpret_cast<Object*>(&self->list + 1));
    if (self->unk0 && self->unk14) {
        self->unk0->f80(self->unkC);
        self->unk0 = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00975020_FUN_00975020.cpp
// FUNCTION: 0x00975020
bool Holder::FUN_00975020(Input* input, Ref* ref, float value) {
    Set(ref->unk0->unk14);
    if (!input || input->unkC != this || !input->unk8 || input->unk8->unk25) return false;
    Data* data = input->unk8;
    bool positive = value != 0.0f;
    for (unsigned i = 0; i < data->unk14; ++i) {
        Guard* guard = &data->unk10[i];
        if (positive && guard->unkC) {
            unsigned expected = guard->unk6;
            if (expected && FUN_00972670((unsigned)(guard->unk10 * value + 0.5)) != expected) return false;
        }
        if (guard->unkC && !owner.Move(guard, guard->unkC)) return false;
    }
    return true;
}

// From src/ThirdParty_Scaleform/0x009776B0_FUN_009776B0.cpp
// FUNCTION: 0x009776B0
void __fastcall FUN_009776B0(char* p) {
 FUN_009759F0(p);
 ((GLock*)(p+0x9fc))->~GLock();
 ((FUN_009D0C90*)(p+0x9a4))->Dispose();
 ((FUN_009D0C90*)(p+0x990))->Dispose();
 ((FUN_009D0C90*)(p+0x954))->Dispose();
 ((FUN_009D0C90*)(p+0x940))->Dispose();
 ((FUN_009D0C90*)(p+0x920))->Dispose();
 FUN_00933BA0(p+0x904);
 FUN_00972B60((unsigned*)(p+0x8ec));
 FUN_0099E960(p+0x8e8);
 FUN_009DFED0(p+0x38);
 FUN_00972AB0((Buffer*)(p+0x20));
 ((GRenderer::EventHandler*)(p+0xc))->GRenderer::EventHandler::~EventHandler();
 ((GFxFontResource::DisposeHandler*)(p+4))->GFxFontResource::DisposeHandler::~DisposeHandler();
}
