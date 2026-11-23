#pragma once
#define DAO_GFX_STATE_INLINE_CONSTRUCTOR
#define DAO_GFX_STATE_INLINE_DESTRUCTOR
#include "GFxState.h"

struct FUN_0090F140 {
    volatile int value;
    __forceinline void operator=(int v) { value = v; }
    void Clear();
};
class GFxTextClipboard : public GFxState {
public:
    FUN_0090F140 unk14;
    int unk18, unk1C, unk20, unk24;
    virtual ~GFxTextClipboard() throw();
    virtual void vf04(int, int);
    GFxTextClipboard();
};

