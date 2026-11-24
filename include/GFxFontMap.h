#pragma once
// GFxFontMap as the game has it: the SDK's class (state type State_FontMap = 0x14 at +0x10, one pImpl pointer at
// +0x14, a virtual destructor).
#include "GFxState.h"
#include <windows.h>

class GFxFontMapImpl;
class GFxFontMap : public GFxState {
    GFxFontMapImpl* pImpl;
public:
    GFxFontMap();
    virtual ~GFxFontMap();

    enum MapFontFlags {
        MFF_Original = 0x0004,
        MFF_Normal = 0x0000,
        MFF_Italic = 0x0001,
        MFF_Bold = 0x0002,
        MFF_BoldItalic = MFF_Italic | MFF_Bold
    };

    bool MapFont(const char* pfontName, const char* pnewFontName, MapFontFlags mff = MFF_Original, float scaleFactor = 1.0f);
};
