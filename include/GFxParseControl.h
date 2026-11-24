#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxParseControl as the game has it: the SDK's class (state type 13, one flags word at +0x14). GFxLoader's
// constructor installs one with no verbose flags.
#include "GFxState.h"

class GFxParseControl : public GFxState {
protected:
    unsigned ParseFlags;
public:
    enum VerboseParseConstants {
        VerboseParseNone = 0x00,
        VerboseParse = 0x01,
        VerboseParseAction = 0x02,
        VerboseParseShape = 0x10,
        VerboseParseMorphShape = 0x20,
        VerboseParseAllShapes = VerboseParseShape | VerboseParseMorphShape,
        VerboseParseAll = VerboseParse | VerboseParseAction | VerboseParseAllShapes
    };

    GFxParseControl(unsigned parseFlagsArg = VerboseParseNone) : GFxState(State_ParseControl), ParseFlags(parseFlagsArg) {}

    inline void SetParseFlags(unsigned parseFlagsArg) { ParseFlags = parseFlagsArg; }
    inline unsigned GetParseFlags() const { return ParseFlags; }

    bool IsVerboseParse() const { return (ParseFlags & VerboseParse) != 0; }
    bool IsVerboseParseShape() const { return (ParseFlags & VerboseParseShape) != 0; }
    bool IsVerboseParseMorphShape() const { return (ParseFlags & VerboseParseMorphShape) != 0; }
    bool IsVerboseParseAction() const { return (ParseFlags & VerboseParseAction) != 0; }
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
