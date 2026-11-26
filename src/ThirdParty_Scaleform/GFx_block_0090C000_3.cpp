#include "GFxLog.h"
#include "gfx/GRefCount.h"
#include "GFxState.h"  // verified class header (tools/adopt.py)
#include <windows.h>

class GFxFontLib : public GFxState {
public:
    void* fontData;
    virtual ~GFxFontLib() throw();
};
class FontData { public: void Clear(int); };
// Destroys the font data, then chains to GFxState and GRefCountBaseImpl.

struct Ref { int pad[2]; LONG count; };
struct Item { Ref* ref; float value; int extra; };
struct Input { Ref** first; Item* second; };
typedef struct {
    Ref* first;
    Ref* second;
    float value;
    int extra;
    void* FUN_0090DAD0(Input* input);
} Output;
// Copies two references and the associated values, incrementing both reference counts.

struct RefObject { int unk0, unk4; LONG refs; };
struct Value {
    int unk0;
    RefObject* unk4;
    RefObject* unk8;
    float unkC;
    int unk10;
    Value* FUN_0090DB20(const Value& other);
};
// Copies the fields and increments both referenced objects' counts.

struct StringData { unsigned length; int unk4, unk8; unsigned char text[1]; };
struct Entry { int next; StringData* str; int unk8, unkC, unk10; };
struct Table { int unk0; unsigned mask; Entry entries[1]; };
unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
int __stdcall FUN_0090F000(char*, char*);
struct HashArgs { unsigned length; const unsigned char* text; };
__forceinline unsigned HashText(HashArgs a) { return FUN_0090F100(a.text, a.length, 0x1505); }
__forceinline unsigned HashEntry(Entry* e, unsigned mask) { StringData* str = e->str; unsigned length = str->length & 0x7fffffff; HashArgs a = {length, str->text}; return HashText(a) & mask; }
struct GHash { Table* table; int FUN_0090DBC0(StringData*** key, unsigned bucket); };
// Searches the hash chain for a matching string.

// From src/ThirdParty_Scaleform/0x0090C4A0_FUN_0090C4A0.cpp
// FUNCTION: 0x0090C4A0 GFxLogBase<GFxLog>::LogError
template void GFxLogBase<GFxLog>::LogError(const char* pfmt, ...) const;

// From src/ThirdParty_Scaleform/0x0090D9C0_FUN_0090D9C0.cpp
// FUNCTION: 0x0090D9C0
GFxFontLib::~GFxFontLib() throw() {
    GFxFontLib* self = this;
    void* data = self->fontData;
    if (data) {
        ((FontData*)data)->Clear(0);
        if (*(void**)data) GMemory::Free(*(void**)data);
        GMemory::Free(data);
    }
}

// From src/ThirdParty_Scaleform/0x0090DAD0_FUN_0090DAD0.cpp
// FUNCTION: 0x0090DAD0
void* Output::FUN_0090DAD0(Input* input) {
    first = *input->first;
    InterlockedExchangeAdd(&first->count, 1);
    Item* item = input->second;
    second = item->ref;
    InterlockedExchangeAdd(&second->count, 1);
    value = item->value;
    extra = item->extra;
    return this;
}

// From src/ThirdParty_Scaleform/0x0090DB20_FUN_0090DB20.cpp
// FUNCTION: 0x0090DB20
Value* Value::FUN_0090DB20(const Value& other) {
    unk0 = other.unk0;
    unk4 = other.unk4;
    InterlockedExchangeAdd(&unk4->refs, 1);
    unk8 = other.unk8;
    InterlockedExchangeAdd(&unk8->refs, 1);
    unkC = other.unkC;
    unk10 = other.unk10;
    return this;
}

// From src/ThirdParty_Scaleform/0x0090DBC0_FUN_0090DBC0.cpp
// FUNCTION: 0x0090DBC0
int GHash::FUN_0090DBC0(StringData*** key, unsigned bucket) {
    unsigned index = bucket;
    Entry* entry = &table->entries[index];
    if (entry->next != -2 && HashEntry(entry, table->mask) == bucket) {
        do {
            if (HashEntry(entry, table->mask) == bucket) { char* rhs = (char*)(**key)->text; char* lhs = (char*)entry->str->text; if (!FUN_0090F000(lhs, rhs)) return index; }
            index = entry->next;
            if (index == -1) break;
            entry = &table->entries[index];
        } while (true);
    }
    return -1;
}
