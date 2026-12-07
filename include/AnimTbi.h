#pragma once
// Drafted by tools/gen_headers.py for AnimTbi: verify and fix; every line is
// from what matched files prove. sizeof 0x3C (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include "Resources.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include <map>
#include <utility>
#include <stddef.h>

class AnimTbi
{
  public:
    struct BlendKey
    {
        const wchar_t *fromClip;
        const wchar_t *toClip;

        __forceinline BlendKey(const wchar_t *from, const wchar_t *to) : fromClip(from), toClip(to)
        {
        }
        bool operator<(const BlendKey &other) const; // 0x00A68FF0
    };

    typedef std::map<BlendKey, void *> BlendMap;
    struct BlendCurves
    {
        BlendMap entries;
        char padC[8];
        void *defaultCurve;

        __forceinline BlendCurves() : defaultCurve(0)
        {
        }
        ~BlendCurves()
        {
        }
        void *&FindValueAddress(const BlendMap::key_type &key); // 0x00A692A0
    };
    AnimTbi(const ECBase::ECString &n);                    // 0x00A69460
    ~AnimTbi();                                            // 0x00A696B0
    float *FindBlendCurve(wchar_t *fromClip, wchar_t *toClip);    // 0x00A69300
    static AnimTbi *Acquire(const ECBase::ECString &name); // 0x00A69770
    void Release();                                        // 0x00A698A0

    static WStringMap<AnimTbi *> s_cache; // 0x00C4C570

    int refCount;            // +0x0 structs.csv
    ECBase::ECString name;   // +0x4 structs.csv
    BlendCurves blendCurves; // +0x20; default curve at +0x34
    Resources file;          // +0x38 structs.csv
};
typedef char AnimTbi_off_refCount[offsetof(AnimTbi, refCount) == 0x0 ? 1 : -1];
typedef char AnimTbi_off_name[offsetof(AnimTbi, name) == 0x4 ? 1 : -1];
typedef char AnimTbi_off_blendCurves[offsetof(AnimTbi, blendCurves) == 0x20 ? 1 : -1];
typedef char AnimTbi_off_defaultBlendCurve
    [offsetof(AnimTbi, blendCurves) + offsetof(AnimTbi::BlendCurves, defaultCurve) == 0x34 ? 1 : -1];
typedef char AnimTbi_off_file[offsetof(AnimTbi, file) == 0x38 ? 1 : -1];
typedef char AnimTbi_size[sizeof(AnimTbi) == 0x3C ? 1 : -1];
