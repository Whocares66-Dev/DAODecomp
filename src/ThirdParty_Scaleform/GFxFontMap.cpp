// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "../../include/GFxFontMap.h"





class GFxFontMapImpl {
public:
    void FUN_0090DD60() throw();
    int FUN_0090DF90(struct Object*);
    void FUN_0090E3C0(const struct Pair*);
};


struct Data { unsigned length, capacity; volatile long refs; char text[1]; };

struct Object { Data* data; Object* FUN_0090F2A0(const char*); };

struct Value { Object ptr; float number; int flags; };

struct Pair { Object* key; Value* value; };

struct Table { int FUN_0090DF90(Object*); void FUN_0090E3C0(const Pair*); };

// From src/ThirdParty_Scaleform/0x0090E440_GFxFontMap_GFxFontMap.cpp
// FUNCTION: 0x0090E440
GFxFontMap::GFxFontMap() : GFxState(GFxState::State_FontMap) {
    pImpl = (GFxFontMapImpl*)new (GMemory::Alloc(4)) int(0);
}

// From src/ThirdParty_Scaleform/0x0090E490_FUN_0090E490.cpp
// FUNCTION: 0x0090E490
GFxFontMap::~GFxFontMap()
{
    GFxFontMapImpl* t = pImpl;
    if (t != 0) {
        t->FUN_0090DD60();
        GMemory::Free(t);
    }
}

// From src/ThirdParty_Scaleform/0x0090E4E0_GFxFontMap_MapFont.cpp
// FUNCTION: 0x0090E4E0
bool GFxFontMap::MapFont(const char* fontName, const char* newFontName, MapFontFlags flags, float scaleFactor) {
    if (!pImpl || !fontName) return false;
    Object* key = (Object*)&fontName;
    key->FUN_0090F2A0(fontName);
    if (pImpl->FUN_0090DF90(key)) {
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
    pImpl->FUN_0090E3C0(&pair);
    p = value.ptr.data;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    p = key->data;
    if (InterlockedExchangeAdd(&p->refs, -1) - 1 == 0) GMemory::Free(p);
    return true;
}

