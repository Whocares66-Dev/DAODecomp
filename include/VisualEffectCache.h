#pragma once
// slot 0 CreateEntry 0x007EAE20; its entries are
// VisualEffectCache::VisualEffectEntry
#include <windows.h>

#include "TwoDimArrayCache.h"
#include "WStringArray.h"
#include "FixedArray.h"

class VisualEffectCache : public TwoDimArrayCache
{
  public:
    __forceinline VisualEffectCache() : TwoDimArrayCache(50)
    {
    }
    class VisualEffectEntry : public TwoDimArrayCache::Entry
    {
      public:
        virtual void Load(); // override slot 1, matched, 0x007E9E00
        VisualEffectEntry();
        unsigned char unk0C;
        unsigned char pauseAnimate;
        unsigned char crustEffect;
        unsigned char fixedOrientation;
        ECBase::ECString blendTreeName;
        ECBase::ECString tint;
        ECBase::ECString durationSound;
        float durationSoundVolume;
        float durationSoundPitch;
        ECBase::ECString impactSound;
        float impactSoundVolume;
        float impactSoundPitch;
        ECBase::ECString cessationSound;
        float cessationSoundVolume;
        float cessationSoundPitch;
        WStringArray modelNames;
        FixedArray<float> sizes;
    };
    virtual VisualEffectEntry *CreateEntry();
};
