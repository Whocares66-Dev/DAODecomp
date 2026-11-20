#include <intrin.h>
template<class T> struct GPoint { T x, y; };
struct GFxCharacter {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C();
    virtual GFxCharacter* GetTopMostMouseEntity(const GPoint<float>& a, bool b, GFxCharacter* c);
};

class GFxMovieRoot {
public:
    char pad0[0x18];
    struct Level { int unk0; GFxCharacter* entity; };
    Level* list;
    int count;
    char pad20[0xA80 - 0x20];
    GFxCharacter** stack;
    int stackCount;
    GFxCharacter* GetTopMostEntity(const GPoint<float>& a, bool b, GFxCharacter* c);
};

// FUNCTION: 0x0094E6D0
GFxCharacter* GFxMovieRoot::GetTopMostEntity(const GPoint<float>& a, bool b, GFxCharacter* c)
{
    GFxCharacter* r = 0;
    for (int i = stackCount - 1; i >= 0; i--) {
        GFxCharacter* p = stack[i]; bool mouse = b; _ReadWriteBarrier(); r = p->GetTopMostMouseEntity(a, mouse, c);
        if (r) return r;
    }
    for (int n = count; n > 0; n--) {
        GFxCharacter* p = list[n - 1].entity; bool mouse = b; _ReadWriteBarrier(); r = p->GetTopMostMouseEntity(a, mouse, c);
        if (r) break;
    }
    return r;
}


