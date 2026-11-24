#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxFontCacheManager: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxFontCacheManager : public GFxState
{
    public:
    struct TextureConfig
    {
        UInt TextureWidth;
        UInt TextureHeight;
        UInt MaxNumTextures;
        UInt MaxSlotHeight;
        UInt SlotPadding;
        UInt TexUpdWidth;
        UInt TexUpdHeight;

        TextureConfig():
        TextureWidth(1024),
        TextureHeight(1024),
        MaxNumTextures(1),
        MaxSlotHeight(48),
        SlotPadding(2),
        TexUpdWidth(256),
        TexUpdHeight(512)
        {}
    };

    GFxFontCacheManager(bool enableDynamicCache=true);
    GFxFontCacheManager(const TextureConfig& config, bool enableDynamicCache=true);
    ~GFxFontCacheManager();

    void InitTextures(GRenderer* ren);

    void GetTextureConfig(TextureConfig* configArg) { *configArg = CacheTextureConfig; }
    void SetTextureConfig(const TextureConfig& config);

    void EnableDynamicCache(bool vArg=true) { DynamicCacheEnabled = vArg; }
    bool IsDynamicCacheEnabled() const { return DynamicCacheEnabled; }

    void SetMaxRasterScale(Float sArg) { MaxRasterScale = sArg; }
    Float GetMaxRasterScale() const { return MaxRasterScale; }

    void SetSteadyCount(UInt nArg) { SteadyCount = nArg; }
    UInt GetSteadyCount() const { return SteadyCount; }

    void SetMaxVectorCacheSize(UInt n);
    UInt GetMaxVectorCacheSize() const { return MaxVectorCacheSize; }

    void SetFauxItalicAngle(Float a);
    Float GetFauxItalicAngle() const { return FauxItalicAngle; }

    void SetFauxBoldRatio(Float r);
    Float GetFauxBoldRatio() const { return FauxBoldRatio; }

    class GFxFontCacheManagerImpl* GetImplementation() { return pCache; }

    private:
    TextureConfig CacheTextureConfig;
    bool DynamicCacheEnabled;
    Float MaxRasterScale;
    UInt SteadyCount;
    UInt MaxVectorCacheSize;
    Float FauxItalicAngle;
    Float FauxBoldRatio;
    // The game's class has one more member here (its constructor stores 1 at +0x48); the SDK's has none.
    int unk48;
    class GFxFontCacheManagerImpl* pCache;
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
