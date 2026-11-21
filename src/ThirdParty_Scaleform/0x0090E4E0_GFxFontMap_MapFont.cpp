#include <windows.h>
namespace GMemory { void __stdcall Free(void*); }
struct Data { unsigned length, capacity; volatile long refs; char text[1]; };
struct Object { Data* data; Object* FUN_0090F2A0(const char*); };
struct Value { Object ptr; float number; int flags; };
struct Pair { Object* key; Value* value; };
struct Table { int FUN_0090DF90(Object*); void FUN_0090E3C0(const Pair*); };
class GFxFontMap { char pad[0x14]; Table* table; public: bool MapFont(const char*, const char*, int, float); };
// FUNCTION: 0x0090E4E0
bool GFxFontMap::MapFont(const char* fontName, const char* newFontName, int flags, float scaleFactor) {
    if (!table || !fontName) return false;
    Object* key = (Object*)&fontName;
    key->FUN_0090F2A0(fontName);
    if (table->FUN_0090DF90(key)) {
        Data* p = key->data;
        if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
        return false;
    }
    Object* name = (Object*)&newFontName;
    name->FUN_0090F2A0(newFontName);
    Value value;
    value.ptr.data = name->data;
    InterlockedExchangeAdd(&value.ptr.data->refs, 1);
    value.number = scaleFactor;
    value.flags = flags;
    Data* p = name->data;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    Pair pair = { key, &value };
    table->FUN_0090E3C0(&pair);
    p = value.ptr.data;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    p = key->data;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    return true;
}

