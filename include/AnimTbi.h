#pragma once
// Drafted by tools/gen_headers.py for AnimTbi: verify and fix; every line is from what matched files prove.
// sizeof 0x3C (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Resources.h"
#include "ECBase/ECString.h"
#include "WStringMap.h"
#include <map>
#include <utility>
#include <stddef.h>

class AnimTbi {
public:
    AnimTbi(const ECBase::ECString& n);  // 0x00A69460
    void* FindBlendCurve(void* fromClip, void* toClip);  // 0x00A69300
    static AnimTbi* Acquire(const ECBase::ECString& name);  // 0x00A69770
    void Release();  // 0x00A698A0

    static WStringMap<void*> s_cache;  // 0x00C4C570

    int refCount;  // +0x0 structs.csv
    ECBase::ECString name;  // +0x4 structs.csv
    std::map<std::pair<wchar_t*,wchar_t*>,void*> blendCurves;  // +0x20 structs.csv
    char pad_002C[0x8];  // +0x2C nothing proves a field here
    void* defaultBlendCurve;  // +0x34 structs.csv
    Resources file;  // +0x38 structs.csv
};
typedef char AnimTbi_off_refCount[offsetof(AnimTbi, refCount) == 0x0 ? 1 : -1];
typedef char AnimTbi_off_name[offsetof(AnimTbi, name) == 0x4 ? 1 : -1];
typedef char AnimTbi_off_blendCurves[offsetof(AnimTbi, blendCurves) == 0x20 ? 1 : -1];
typedef char AnimTbi_off_defaultBlendCurve[offsetof(AnimTbi, defaultBlendCurve) == 0x34 ? 1 : -1];
typedef char AnimTbi_off_file[offsetof(AnimTbi, file) == 0x38 ? 1 : -1];
typedef char AnimTbi_size[sizeof(AnimTbi) == 0x3C ? 1 : -1];
