#pragma once
#include "GFxState.h"
#include <windows.h>

class GFxFontMapData;
class GFxFontMap : public GFxState {
public:
    GFxFontMap();
    virtual ~GFxFontMap() throw();
    bool MapFont(const char*, const char*, int, float);
    union { int* unk14; GFxFontMapData* table; };
};
