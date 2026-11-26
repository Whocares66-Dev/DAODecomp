#pragma once
// slot 0 CreateEntry 0x007EAE20; its entries are VisualEffectCache::VisualEffectEntry
#include <windows.h>

#include "TwoDimArrayCache/Entry.h"
#include "WStringArray.h"
#include "FixedArray.h"

class VisualEffectCache : public TwoDimArrayCache {
public:
    class VisualEffectEntry : public TwoDimArrayCache::Entry {
    public:
        virtual ~VisualEffectEntry();  // slot 0, 0x007EAF40
        virtual void Load();  // override slot 1, matched, 0x007E9E00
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
    virtual VisualEffectEntry* CreateEntry();
};
