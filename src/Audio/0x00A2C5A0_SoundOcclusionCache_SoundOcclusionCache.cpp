// Candidate for 0x00A2C5A0 SoundOcclusionCache::SoundOcclusionCache.

#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
namespace Math {

}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    void resize(unsigned int count);
private:
    int pad[4];
};
}

struct SoundVec3 {
    float x, y, z;
};

class SoundOcclusionCache {
public:
    SoundOcclusionCache();

    struct Entry {
        SoundVec3 from;
        int pad0;
        SoundVec3 to;
        int pad1[5];
    };

private:
    float unk0;                                  // +0x00
    std::vector<Math::CollisionOutputParameter> hits;  // +0x04
    int pad1[(0x20 - 0x14) / 4];
    Entry entries[8];                            // +0x20
};

// FUNCTION: 0x00A2C5A0
SoundOcclusionCache::SoundOcclusionCache()
    : hits(0)
{
    entries[0].from.x = 0.0f;
    entries[0].from.y = 0.0f;
    entries[0].from.z = 0.0f;
    entries[0].to.x = 0.0f;
    entries[0].to.y = 0.0f;
    entries[0].to.z = 0.0f;
    entries[1].from.x = 0.0f;
    entries[1].from.y = 0.0f;
    entries[1].from.z = 0.0f;
    entries[1].to.x = 0.0f;
    entries[1].to.y = 0.0f;
    entries[1].to.z = 0.0f;
    entries[2].from.x = 0.0f;
    entries[2].from.y = 0.0f;
    entries[2].from.z = 0.0f;
    entries[2].to.x = 0.0f;
    entries[2].to.y = 0.0f;
    entries[2].to.z = 0.0f;
    entries[3].from.x = 0.0f;
    entries[3].from.y = 0.0f;
    entries[3].from.z = 0.0f;
    entries[3].to.x = 0.0f;
    entries[3].to.y = 0.0f;
    entries[3].to.z = 0.0f;
    entries[4].from.x = 0.0f;
    entries[4].from.y = 0.0f;
    entries[4].from.z = 0.0f;
    entries[4].to.x = 0.0f;
    entries[4].to.y = 0.0f;
    entries[4].to.z = 0.0f;
    entries[5].from.x = 0.0f;
    entries[5].from.y = 0.0f;
    entries[5].from.z = 0.0f;
    entries[5].to.x = 0.0f;
    entries[5].to.y = 0.0f;
    entries[5].to.z = 0.0f;
    entries[6].from.x = 0.0f;
    entries[6].from.y = 0.0f;
    entries[6].from.z = 0.0f;
    entries[6].to.x = 0.0f;
    entries[6].to.y = 0.0f;
    entries[6].to.z = 0.0f;
    entries[7].from.x = 0.0f;
    entries[7].from.y = 0.0f;
    entries[7].from.z = 0.0f;
    entries[7].to.x = 0.0f;
    entries[7].to.y = 0.0f;
    entries[7].to.z = 0.0f;
    unk0 = 0.0f;
    hits.resize(0x30);
}
