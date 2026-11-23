#pragma once
#include "GRefCountBase.h"
#include <windows.h>
class GFxState : public GRefCountBase<GFxState> {
public:
    __forceinline GFxState() throw() : unk10(0x14) { SetRefCountMode(1); }
    virtual ~GFxState() throw() {}
    int unk10;
};
class GFxFontMapData;
class GFxFontMap : public GFxState {
public:
    GFxFontMap();
    virtual ~GFxFontMap() throw();
    bool MapFont(const char*, const char*, int, float);
    union { int* unk14; GFxFontMapData* table; };
};
