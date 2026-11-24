#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxFontPackParams: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxFontResource;

class GFxFontPackParams : public GFxState
{
    public:
    struct TextureConfig
    {

        int NominalSize;

        int PadPixels;

        int TextureWidth, TextureHeight;

        TextureConfig() :
        NominalSize(48),
        PadPixels(3),
        TextureWidth(1024),
        TextureHeight(1024)
        {}
    };

    public:
    GFxFontPackParams() :
    GFxState(State_FontPackParams),
    SeparateTextures(false),
    GlyphCountLimit(0)
    {}

    static const Float GlyphBoundBox;

    void GetTextureConfig(TextureConfig* configArg) { *configArg = PackTextureConfig; }

    void SetTextureConfig(const TextureConfig& config);

    bool GetUseSeparateTextures() const { return SeparateTextures; }
    void SetUseSeparateTextures(bool flagArg) { SeparateTextures = flagArg; }

    int GetGlyphCountLimit() const { return GlyphCountLimit; }
    void SetGlyphCountLimit(int limArg) { GlyphCountLimit = limArg; }

    Float GetDrawGlyphScale(int nominalGlyphHeight);

    static Float GSTDCALL GetTextureGlyphMaxHeight(const GFxFontResource* f);

    virtual StateType GetStateType() const { return State_FontPackParams; }

    private:

    TextureConfig PackTextureConfig;

    bool SeparateTextures;

    int GlyphCountLimit;
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
