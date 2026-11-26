
namespace GMemory { void __stdcall Free(void*); }
struct Ref { int count; char flag; };
class FUN_009B3C50Class;
struct Ops { void (__fastcall *first)(FUN_009B3C50Class*); void (__fastcall *second)(FUN_009B3C50Class*, int); };
class FUN_009B3C50Class { public: char pad[8]; Ops* ops; bool FUN_009B3C50(unsigned); };
class FUN_00934200Class { public: char pad[0x54]; Ref* ref; FUN_009B3C50Class* object; bool FUN_00934200(unsigned); };
// Releases the reference when its flag is clear, then invokes operations on the retained object.

struct State { int pad0[1]; void* output; int pad8; int pad0c[3]; int* args; int argCount; };
void FUN_009333D0(int*, const char*);
char* __fastcall FUN_00983430(State*, void*, unsigned);
typedef char* (__thiscall *Lookup)(State*, unsigned);
struct Operand { int FUN_00983C00(int*); };
struct Holder { unsigned char Run(unsigned); };
struct Value { void FUN_00983360(); };
// Forwards a parsed key argument into a key toggle check and records the result.

namespace GMemory { void __stdcall Free(void*); }
template<class T> struct GArrayDataBase;
void __fastcall FUN_00985E80(void*, void*, unsigned);
template<class T> struct GArrayDataBase { T* data; unsigned size, capacity; void Resize(unsigned); };

struct Node {
    const char* text;
    void* manager;
    Node* lowercase;
    int refs;
    unsigned hash;
    void FUN_009808A0();
};

struct StringRef {
    Node* node;
    __forceinline bool equals(const StringRef& other) const {
        if (!other.node->lowercase)
            other.node->FUN_009808A0();
        return node->lowercase == other.node->lowercase;
    }
};

struct Entry { int next; StringRef key; int unk8, unkC, unk10;
    __forceinline bool matches(const StringRef* s) const { return s->equals(key); }
};
struct Table { int unk0; unsigned mask; Entry entries[1]; };
struct HashTable {
    Table* table;
    int FUN_00935150(const StringRef* const& key, unsigned index);
};
// Searches a chain for the key's value and returns its index.

class RefObj { public: char pad[12]; int unkC; void FUN_009802B0(); };
class RefThingCtor { public: unsigned char tag; int FUN_00982CA0(char*); void* FUN_00983980(RefObj**, void*, int); };
class ScaleformContext { public: int FUN_00934930(void*, int); int FUN_00935650(RefThingCtor*); };
void __cdecl FUN_009333D0(ScaleformContext*, const char*);
// Resolves a movie clip path from an object or a string.

namespace GMemory { void __stdcall Free(void*); }
struct Item { int* ref; int unk4; };
struct Array { Item* items; unsigned size; void FUN_00924580(unsigned); };
// Copies reference-counted entries from another array.

struct FUN_009362F0_State {
    void* data;
    unsigned int unk4;
    unsigned int unk8;
    void Clear();
};
namespace GMemory { void __stdcall Free(void* ptr); }

// Clears the buffer when its packed state permits release.

namespace GMemory { void __stdcall Free(void* ptr); }
struct Owner936D10 {
    void FUN_00934BF0(int value);
    void* data;
};
// Forwards cleanup, then frees the stored allocation.

struct Cursor { int current; int unk4; unsigned end; void FUN_00925520(); };
struct Owner { int pad0[2]; Cursor cursor; void FUN_00936EC0(int*); };

struct BufferState { unsigned char* current; int pad4; unsigned char* end; void FUN_00925520(); };
struct ScaleformWriter { int pad0[2]; BufferState buffer; void FUN_00936F20(unsigned char* value); };

struct State;
void __fastcall FUN_00925520(State* s);

struct Target {
    void FUN_00982B90(int v);
};

struct Owner936FC0 {
    int pad0[2];
    Target* cur;      // +0x08
    int pad1;         // +0x0c
    unsigned limit;   // +0x10
    void Method(int* p);
};

// Steps the cursor by 0x10; past the limit, refills through FUN_00925520; then forwards *p to the cursor's target.

// From src/ThirdParty_Scaleform/0x00934200_FUN_00934200.cpp
// FUNCTION: 0x00934200
bool FUN_00934200Class::FUN_00934200(unsigned index) {
 if (object && !ref->flag) {
  Ref* r = ref;
  if (r && --r->count == 0) GMemory::Free(r);
  ref = 0; object = 0;
 }
 FUN_009B3C50Class* p = object;
 if (p) {
  p->ops->first(p); p->ops->first(p); p->ops->second(p, 0);
  bool result = p->FUN_009B3C50(index);
  p->ops->second(p, 0);
  return result;
 }
 return false;
}

// From src/ThirdParty_Scaleform/0x00934380_FUN_00934380.cpp
// FUNCTION: 0x00934380
void FUN_00934380(State* self) {
    if (self->argCount < 1) {
        FUN_009333D0(self->args, "Error: KeyIsToggled needs one Argument (the key code)\n");
        return;
    }
    int result = ((Operand*)((Lookup)FUN_00983430)(self, 0))->FUN_00983C00(self->args);
    char* state = *(char**)((char*)self + 8);
    Holder* owner = state ? (Holder*)(state - 0x10) : 0;
    unsigned char toggled = owner->Run(result);
    Value* output = (Value*)self->output;
    output->FUN_00983360();
    ((char*)output)[4] = toggled;
    ((char*)output)[0] = 2;
}

// From src/ThirdParty_Scaleform/0x00934DA0_GArrayDataBase_Resize.cpp
// FUNCTION: 0x00934DA0
template<class T> void GArrayDataBase<T>::Resize(unsigned count)
{
    unsigned flags = ((volatile unsigned*)this)[2];
    unsigned cap = flags & 0x3fffffff;
    size = count;
    if (!count) {
        unsigned mode = flags >> 30;
        if (!mode || ((((unsigned char)(mode >> 1) & 1) == 0) || cap <= count) && !(mode & 1)) {
            capacity = flags & 0xc0000000;
            if (data) GMemory::Free(data);
            data = 0;
        }
    } else if (count > cap || count <= (cap >>= 1)) {
        FUN_00985E80(this, (void*)cap, count + (count >> 2));
    }
}
template struct GArrayDataBase<int>;

// From src/ThirdParty_Scaleform/0x00935150_FUN_00935150.cpp
// FUNCTION: 0x00935150
int HashTable::FUN_00935150(const StringRef* const& key, unsigned index) {
    Table* t = table;
    Entry* e = &t->entries[index];
    unsigned current = index;
    if (e->next == -2 || (e->key.node->hash & t->mask) != index) return -1;
    do {
        if ((t->mask & e->key.node->hash) == index) {
            if (e->matches(key)) return current;
        }
        current = e->next;
        if (current == -1) return -1;
        t = table;
        e = &t->entries[current];
    } while (true);
}

// From src/ThirdParty_Scaleform/0x00935650_FUN_00935650.cpp
// FUNCTION: 0x00935650
int ScaleformContext::FUN_00935650(RefThingCtor* value) {
    if (value->tag == 7) return value->FUN_00982CA0((char*)this);
    if (value->tag == 5) {
        int result = FUN_00934930(value->FUN_00983980((RefObj**)&value, this, -1), 0);
        RefObj* ref = (RefObj*)value;
        if (--ref->unkC == 0) ref->FUN_009802B0();
        return result;
    }
    FUN_009333D0(this, "Error: Invalid movie clip path; neither string nor object\n");
    return 0;
}

// From src/ThirdParty_Scaleform/0x00935740_FUN_00935740.cpp
// FUNCTION: 0x00935740
void __fastcall FUN_00935740(Array* self, void*, const Array* other) {
    self->FUN_00924580(other->size);
    for (unsigned i = 0; i < self->size; ++i) {
        Item* dst = &self->items[i];
        Item* src = &other->items[i];
        int* p = src->ref;
        if (p) ++*p;
        p = dst->ref;
        if (p && --*p == 0) GMemory::Free(p);
        dst->ref = src->ref;
        dst->unk4 = src->unk4;
    }
}

// From src/ThirdParty_Scaleform/0x009362F0_FUN_009362F0.cpp
// FUNCTION: 0x009362F0
void FUN_009362F0_State::Clear() {
    unsigned int state = unk8;
    unsigned int flags = state >> 30;
    unk4 = 0;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || !((state & 0x3fffffff) > 0)) && !(flags & 1)) {
        unk8 = state & 0xc0000000;
        if (data) GMemory::Free(data);
        data = 0;
    }
}

// From src/ThirdParty_Scaleform/0x00936D10_FUN_00936D10.cpp
// FUNCTION: 0x00936D10
void __fastcall FUN_00936D10(Owner936D10* self) {
    self->FUN_00934BF0(0);
    if (self->data)
        GMemory::Free(self->data);
}

// From src/ThirdParty_Scaleform/0x00936EC0_FUN_00936EC0.cpp
// FUNCTION: 0x00936EC0
void Owner::FUN_00936EC0(int* value) {
    cursor.current += 0x10;
    if ((unsigned)cursor.current >= cursor.end)
        cursor.FUN_00925520();
    int* item = (int*)cursor.current;
    if (item) {
        int data = *value;
        *(unsigned char*)item = 4;
        *(int*)((char*)item + 4) = data;
    }
}

// From src/ThirdParty_Scaleform/0x00936F20_FUN_00936F20.cpp
// FUNCTION: 0x00936F20
void ScaleformWriter::FUN_00936F20(unsigned char* value) {
    buffer.current += 0x10;
    if (buffer.current >= buffer.end) buffer.FUN_00925520();
    unsigned char* record = buffer.current;
    if (record) {
        unsigned char byte = *value;
        *record = 2;
        record[4] = byte;
    }
}

// From src/ThirdParty_Scaleform/0x00936FC0_FUN_00936FC0.cpp
// FUNCTION: 0x00936FC0
void Owner936FC0::Method(int* p) {
    cur = (Target*)((char*)cur + 0x10);
    if ((unsigned)cur >= limit) FUN_00925520((State*)&cur);
    if (cur != 0) cur->FUN_00982B90(*p);
}
