#include <new>
#include <intrin.h>
#include <string.h>
#include "Elem16.h"  // verified class header (tools/adopt.py)

class GMemory {
public:
    static void __stdcall Free(void*);
};

struct Value {
    unsigned char type;
    char pad[15];
    void FUN_00983360();
    __forceinline Value() : type(0) {}
    __forceinline ~Value() {
        if (type >= 5) FUN_00983360();
    }
};

struct GFxArrayData {
    Value* data;
    unsigned size;
    unsigned capacity;
    void FUN_009229C0(unsigned);
    void FUN_00924320(unsigned);
    __forceinline void ReserveZero(unsigned requested) {
        unsigned flags = capacity >> 30;
        if (flags) {
            if ((unsigned char)(flags >> 1) & 1) {
                if (requested < (capacity & 0x3fffffff)) return;
            }
            if (flags & 1) return;
        }
        (volatile unsigned&)capacity = capacity & 0xc0000000;
        Value* ptr = (Value* volatile&)data;
        if (ptr) GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes the array, releasing discarded values and default-constructing new ones.

struct Impl;
typedef void (__fastcall *ReleaseFn)(struct Obj* self, int arg);
struct Vt { int unk0; ReleaseFn release; };
struct Obj { int unk0; int unk4; Vt* vt; };
struct Node { int unk0; int unk4; int unk8; int refCount; void FUN_009802B0(); __forceinline void Release() { if (--refCount == 0) FUN_009802B0(); } };
struct Entry { int key; Node* node; int unk8; Obj* obj; };
struct Table { int unk0; int count; Entry entries[1]; };

void __stdcall Free(void* ptr);

struct Holder { Table* table; };

// Destroys every live entry of the table (releases its object and node refcount), then frees the table.

#pragma intrinsic(_ReadWriteBarrier)

struct Pair {
    int start, size;
};

struct Range {
    unsigned start, size;
    int style;
    unsigned active, hover;
    bool Check(Pair*) throw();
};

struct GFxTextFormat {
    int data[11];
    GFxTextFormat() throw();
    ~GFxTextFormat() throw();
    GFxTextFormat FUN_009A0EE0(const GFxTextFormat&) const throw();
    GFxTextFormat& FUN_00925AC0(const GFxTextFormat&) throw();
};

struct TextThing {
    void FUN_0098D690(unsigned, unsigned);
    void FUN_0098D040(int, unsigned, int);
};

struct FUN_00990DC0_Object {
    char pad0[16];
    TextThing* text;
    void FUN_00990DC0(GFxTextFormat*, void*, unsigned);
};

struct StyleMap {
    GFxTextFormat* FUN_009ABCF0(int, const char*, unsigned);
};

struct StyleSheet {
    int pad0[12];
    StyleMap map;

    __forceinline GFxTextFormat* Lookup(const char* name) {
        return map.FUN_009ABCF0(0, name, -1);
    }
};

struct Slot {
    unsigned index;  // One-based range index, or zero when no range is selected.
    bool hover, active;
    char pad6[2];
};

__forceinline bool findRange(Range* search, unsigned count, Pair* pair, unsigned& i) {
    do {
        if (search->Check(pair))
            return true;
        ++i;
        ++search;
    } while (i < count);
    return false;
}

struct State {
    StyleSheet* styles;
    Range* ranges;
    unsigned count;
    int unkC;
    Slot slots[1];
};

struct FUN_00925E10_Object {
    char pad0[0x9c];
    FUN_00990DC0_Object* text;
    char padA0[0x2c];
    State* state;
    void FUN_00925E10(unsigned, unsigned, Pair*) throw();
};

// Updates active and hover counts for a link range and reapplies its text style.

// Scaleform-style array of 16-byte elements: InsertAt.
struct Array16 {
    Elem16* data; unsigned size;
    void FUN_009243E0(unsigned capacity);
    void FUN_009261F0(unsigned index, const Elem16* value);
};

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned count);
};

struct GASValue {
    unsigned char type;
    int unk4[3];
};

struct Block {
    GASValue values[32];
    Block* next;
};

typedef struct {
    GASValue* current;
    GASValue* begin;
    GASValue* end;
    GASValue* previous;
    GArrayDataBase<Block*> blocks;
    Block* freeBlocks;
} Context;

// Recycles the empty stack page or clears the first value when the last page is empty.

struct X {
    void* value;
    void FUN_00924320(int);
    void FUN_00926EA0();
};
void __stdcall GMemory_Free(void* ptr);

unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);

struct FUN_00926EC0_Object {
    int* table;
    int FUN_009247B0(int* entry, int hash);
    int* FUN_00926EC0(int* entry);
};

// Returns the entry following a successful lookup.

// Advances a cursor by 0x10 bytes; when it has run past the end, calls the
// refill helper; then forwards p to the helper at the new cursor if it is set.

struct State;
void __fastcall FUN_00925520(State* s);
struct Target {
    void FUN_00982a50(void* b);   // thiscall: this = the cursor's value, b on the stack, ret 4
};

struct Cursor {
    int pad0[2];
    char* cur;   // +0x08
    int pad1;    // +0x0c
    char* end;   // +0x10
    void FUN_00926F20(void* p);
};

struct Inner { void FUN_009265F0(int, void*); };
struct Wrapper { Inner* unk0; int unk4; void Forward(void* p); };

struct ArrayOwner { void* unk0; int index; };
struct Array { int unk0; int count; void FUN_00926580(int); };
// Forwards a valid stored index to the array object's element operation.

// From src/ThirdParty_Scaleform/0x00924320_FUN_00924320.cpp
// FUNCTION: 0x00924320
void GFxArrayData::FUN_00924320(unsigned n) {
    unsigned old = size;
    size = n;
    for (unsigned i = n; i < old; ++i) {
        data[i].~Value();
    }
    unsigned cap = capacity & 0x3fffffff;
    if (!n) {
        ReserveZero(n);
    } else if (size > cap || size <= (cap >> 1)) {
        FUN_009229C0(size + (size >> 2));
    }
    for (unsigned i = old; i < n; ++i) {
        new (data + i) Value;
    }
}

// From src/ThirdParty_Scaleform/0x00924890_FUN_00924890.cpp
// FUNCTION: 0x00924890
void __fastcall FUN_00924890(Holder* h)
{
    if (h->table != 0) {
        unsigned n = h->table->count;
        for (unsigned i = 0; i <= n; i++) {
            Entry* e = &h->table->entries[i];
            if (e->key != -2) {
                if (e->obj != 0)
                    e->obj->vt->release(e->obj, 0);
                e->node->Release();
                e->key = -2;
            }
        }
        Free(h->table);
        h->table = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00925E10_FUN_00925E10.cpp
// FUNCTION: 0x00925E10
void FUN_00925E10_Object::FUN_00925E10(unsigned action, unsigned index, Pair* pair) throw() {
    State* s = state;
    if (!s || !s->styles)
        return;

    const char* style = 0;
    Range* range;
    switch (action) {
    case 0: {
        unsigned slot = index;
        if (s->slots[slot].index > 0) {
            if (s->slots[slot].active)
                return;
            s->slots[slot].active = true;
            range = &state->ranges[state->slots[slot].index - 1];
            if (range->active > 0) {
                _ReadWriteBarrier();
                ++range->active;
                return;
            }
        } else {
            unsigned count = s->count;
            unsigned i = 0;
            if (i >= count)
                return;
            if (!findRange(s->ranges, count, pair, i))
                return;
            Range* base = state->ranges;
            range = base + i;
            state->slots[slot].index = ++i;
            state->slots[slot].active = true;
        }

        if (!range)
            return;
        if (range->active++)
            return;
        style = "a:active";
        break;
    }
    case 1: {
        if (s->slots[index].index <= 0 || !s->slots[index].active)
            return;
        state->slots[index].active = false;
        {
            unsigned i = state->slots[index].index - 1;
            if (!state->slots[index].hover)
                state->slots[index].index = 0;
            range = &state->ranges[i];
        }

        if (range->active > 0) {
            _ReadWriteBarrier();
            --range->active;
            _ReadWriteBarrier();
            if (range->active != 0)
                return;
            if (range->hover > 0)
                style = "a:hover";
        }
        break;
    }
    case 2: {
        unsigned slot = index;
        if (s->slots[slot].index > 0) {
            if (s->slots[slot].hover)
                return;
            s->slots[slot].hover = true;
            range = &state->ranges[state->slots[slot].index - 1];
            if (range->hover > 0) {
                _ReadWriteBarrier();
                ++range->hover;
                return;
            }
        } else {
            unsigned count = s->count;
            unsigned i = 0;
            if (i >= count)
                return;
            if (!findRange(s->ranges, count, pair, i))
                return;
            Range* base = state->ranges;
            range = base + i;
            state->slots[slot].index = ++i;
            state->slots[slot].hover = true;
        }

        if (!range || range->active)
            return;
        if (range->hover++)
            return;
        style = "a:hover";
        break;
    }
    case 3: {
        if (s->slots[index].index <= 0 || !s->slots[index].hover)
            return;
        state->slots[index].hover = false;
        range = &state->ranges[state->slots[index].index - 1];
        if (!state->slots[index].active)
            state->slots[index].index = 0;

        if (range->hover > 0) {
            _ReadWriteBarrier();
            --range->hover;
            _ReadWriteBarrier();
            if (range->hover != 0)
                return;
            if (range->active > 0)
                style = "a:active";
        }
        break;
    }
    default:
        return;
    }

    if (range->style) {
        unsigned start = range->start, end = start + range->size;
        FUN_00990DC0_Object* document = text;
        document->text->FUN_0098D690(start, end >= start ? end - start : 0);
        int oldStyle = range->style;
        document = text;
        document->text->FUN_0098D040(oldStyle, start, -1);
    }

    if (style) {
        GFxTextFormat* selected = state->styles->Lookup(style);
        if (selected) {
            GFxTextFormat* anchor = state->styles->Lookup("a");
            GFxTextFormat* link = state->styles->Lookup("a:link");
            GFxTextFormat format;
            if (anchor)
                format.FUN_00925AC0(format.FUN_009A0EE0(*anchor));
            if (link)
                format.FUN_00925AC0(format.FUN_009A0EE0(*link));
            format.FUN_00925AC0(format.FUN_009A0EE0(*selected));
            text->FUN_00990DC0(&format, (void*)range->start, range->start + range->size);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009261F0_FUN_009261F0.cpp
// FUNCTION: 0x009261F0
void Array16::FUN_009261F0(unsigned index, const Elem16* value)
{
    FUN_009243E0(size + 1);
    if (index < size - 1)
    {
        memmove(reinterpret_cast<unsigned (*)[4]>(data) + index + 1,
                reinterpret_cast<unsigned (*)[4]>(data) + index, (size - index - 1) * 16);
    }
    unsigned* dst = reinterpret_cast<unsigned*>(data) + index * 4;
    if (dst)
    {
        memcpy(dst, value, 16);
    }
}

// From src/ThirdParty_Scaleform/0x00926290_FUN_00926290.cpp
// FUNCTION: 0x00926290
void __fastcall FUN_00926290(Context* p) {
    if (p->blocks.size > 1) {
        unsigned count = static_cast<unsigned>(*reinterpret_cast<const unsigned __int64*>(&p->blocks.size));
        Block* block = p->blocks.data[count - 1];
        block->next = p->freeBlocks;
        p->freeBlocks = block;

        GArrayDataBase<Block*>* array = &p->blocks;
        array->Resize(array->size - 1);
        p->begin = array->data[array->size - 1]->values;
        p->end = p->begin + 32;
        p->current = p->end - 1;

        unsigned n = static_cast<volatile unsigned&>(p->blocks.size);
        if (n > 1)
            p->previous = p->blocks.data[n - 2]->values + 31;
        else
            p->previous = p->begin;
    } else {
        ++p->current;
        if (p->current)
            p->current->type = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00926EA0_FUN_00926EA0.cpp
// FUNCTION: 0x00926EA0
void X::FUN_00926EA0() {
    FUN_00924320(0);
    if (value)
        GMemory_Free(value);
}

// From src/ThirdParty_Scaleform/0x00926EC0_FUN_00926EC0.cpp
// FUNCTION: 0x00926EC0
int* FUN_00926EC0_Object::FUN_00926EC0(int* entry) {
    if (table != 0) {
        unsigned length = *(unsigned*)*entry & 0x7fffffff;
        int* words = (int*)*entry;
        const unsigned char* text = (const unsigned char*)(words + 3);
        unsigned value = FUN_0090F100(text, length, 0x1505);
        int* slots = table;
        int key = slots[1];
        int index = FUN_009247B0(entry, key & value);
        if (index >= 0) {
            int* result = table + (index * 3 + 3);
            if (result != 0)
                return result + 1;
        }
    }
    return 0;
}

// From src/ThirdParty_Scaleform/0x00926F20_FUN_00926F20.cpp
// FUNCTION: 0x00926F20
void Cursor::FUN_00926F20(void* p) {
    cur += 0x10;
    if (!(cur < end)) FUN_00925520((State*)&cur);
    if (cur != 0) ((Target*)cur)->FUN_00982a50(p);
}

// From src/ThirdParty_Scaleform/0x00927110_FUN_00927110.cpp
// FUNCTION: 0x00927110
void Wrapper::Forward(void* p) { unk0->FUN_009265F0(unk4 + 1, p); }

// From src/ThirdParty_Scaleform/0x00927130_FUN_00927130.cpp
// FUNCTION: 0x00927130
void __fastcall FUN_00927130(ArrayOwner* self) {
    int index = self->index;
    if (index >= 0 && (unsigned)index < (unsigned)((Array*)self->unk0)->count)
        ((Array*)self->unk0)->FUN_00926580(index);
}
