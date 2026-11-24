#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxFontMap as the game has it: the SDK's class (state type State_FontMap = 0x14 at +0x10, one pImpl pointer at
// +0x14, a virtual destructor).
#include "GFxState.h"
#include "GFxString.h"
#include "GFxLoaderForward.h"

class GFxFontMap : public GFxState
{
    class GFxFontMapImpl *pImpl;
    public:
    GFxFontMap();
    virtual ~GFxFontMap();

    enum MapFontFlags
    {

        MFF_Original = 0x0004,

        MFF_Normal = 0x0000,
        MFF_Italic = 0x0001,
        MFF_Bold = 0x0002,
        MFF_BoldItalic = MFF_Italic | MFF_Bold,
    };

    class MapEntry
    {
        public:
        GFxString Name;
        Float ScaleFactor;
        MapFontFlags Flags;

        MapEntry():ScaleFactor(1.f) { Flags = MFF_Original; }
        MapEntry(const GFxString& nameArg, MapFontFlags flagsArg, Float scaleFactorArg = 1.0f) :
        Name(nameArg), ScaleFactor(scaleFactorArg), Flags(flagsArg) { }
        MapEntry(const MapEntry &srcArg) : Name(srcArg.Name), ScaleFactor(srcArg.ScaleFactor), Flags(srcArg.Flags) { }
        MapEntry& operator = (const MapEntry &srcArg)
        { Name = srcArg.Name; ScaleFactor = srcArg.ScaleFactor; Flags = srcArg.Flags; return *this; }

        UInt UpdateFontFlags(UInt originalFlagsArg)
        {
            return (Flags == MFF_Original) ? originalFlagsArg :
            ((originalFlagsArg & ~MFF_BoldItalic) | Flags);
        }
    };

    bool MapFont(const char* pfontName, const char* pnewFontName,
    MapFontFlags mff = MFF_Original, Float scaleFactor = 1.0f);

    bool MapFont(const wchar_t* pfontName, const wchar_t* pnewFontName,
    MapFontFlags mff = MFF_Original, Float scaleFactor = 1.0f);

    bool GetFontMapping(MapEntry* pentry, const char *pfontName);
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
