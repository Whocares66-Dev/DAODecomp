#pragma once

#include "Resources.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include "Map.h"

class AnimTbi
{
  public:
    struct BlendKey
    {
        const wchar_t *fromClip;
        const wchar_t *toClip;

        bool operator<(const BlendKey &other) const; // 0x00A68FF0
    };

    typedef Map<BlendKey, float *> BlendCurves;

    AnimTbi(const ECBase::ECString &n);                        // 0x00A69460
    ~AnimTbi();                                                // 0x00A696B0
    float *FindBlendCurve(const wchar_t *fromClip, const wchar_t *toClip); // 0x00A69300
    static AnimTbi *Acquire(const ECBase::ECString &name);     // 0x00A69770
    void Release();                                            // 0x00A698A0

    static WStringMap<AnimTbi *> s_cache; // 0x00C4C570

    int refCount;            // +0x00
    ECBase::ECString name;   // +0x04
    BlendCurves blendCurves; // +0x20; default curve at +0x34
    Resources file;          // +0x38
};
