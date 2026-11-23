#pragma once

#include <new>

struct FUN_00917220 {
    unsigned char* current;
    unsigned remaining;
    void* FUN_00917640(unsigned);
};

struct Color;

template<class T> struct GArrayDataBase {
    T* data;
    unsigned size;
    unsigned capacity;
    void Resize(unsigned);
};

struct BackgroundState {
    char pad00[0x28];
    struct ArenaOwner* arena;
    char pad2c[0x2b8];
    unsigned index;
    char pad2e8[4];
    GArrayDataBase<Color*> arrays[1];
};

struct ArenaOwner { char pad[0x10]; FUN_00917220 arena; };

struct Color { unsigned int value; Color() {} __forceinline Color(const Color &x) : value(x.value) {} void FUN_00951620(BackgroundState*); };

#include "GASExecuteTag.h"

class GFxSetBackgroundColor : public GASExecuteTag {
public:

    virtual void vf0C(void*);  /* override slot 3, not yet matched */

    static void __stdcall FUN_00911A00(BackgroundState* state, int unused);
    virtual void NoOp_4(void*);

    Color color;  // +0x4 own, 1 files [width from tsv]; also: int color (used, 1 files)
};





