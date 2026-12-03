#include "SoundOcclusionCache.h"

// FUNCTION: 0x00A2C560
void SoundOcclusionCache::Invalidate()
{
    entries[0].occlusion = -1.0f;
    entries[1].occlusion = -1.0f;
    entries[2].occlusion = -1.0f;
    entries[3].occlusion = -1.0f;
    entries[4].occlusion = -1.0f;
    entries[5].occlusion = -1.0f;
    entries[6].occlusion = -1.0f;
    entries[7].occlusion = -1.0f;
}

template <> ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int);

// FUNCTION: 0x00A2C5A0
SoundOcclusionCache::SoundOcclusionCache() : hits(0)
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
    hits.Reserve(0x30);
}

#include "SoundOcclusionCache.h"
#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "CRules.h"
#include "GdaStore.h"
#include "C2DASource.h"
#include "Math/Vector3.h"
#include "World.h"
#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

// Out of line (0x0046C760, folded): known not to throw, so each exit path
// calls it without an unwind-state store.
template __declspec(noinline) void std::vector<float>::_Tidy() throw();
template <> __forceinline ECBase::ECDynArray<float>::~ECDynArray()
{
}

// Out of line in the exe (0x0067D390, one folded body for every 4-byte
// element), but its body is visible in this unit: the caller keeps the
// distance array's start in a register across the calls in the scan loop.
template <> inline __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const
{
    return this->_Myfirst == 0 ? 0 : (size_type)(this->_Mylast - this->_Myfirst);
}

static __forceinline unsigned int DistanceCount(const ECBase::ECDynArray<float> &a)
{
    return reinterpret_cast<const std::vector<unsigned int> *>(&a)->size();
}

// The out-of-range hit (0x00BF9CB0), the pattern of ECDynArray::operator[].
extern Math::CollisionOutputParameter g_collisionOutputParameter;
static __forceinline Math::CollisionOutputParameter &HitAt(ECBase::ECDynArray<Math::CollisionOutputParameter> &hits,
                                                           unsigned int i)
{
    if (i < hits.InlineSize())
        return hits.CheckedAt(i);
    return g_collisionOutputParameter;
}
extern CRules *g_rules;

// FUNCTION: 0x00A2C700
unsigned char SoundOcclusionCache::Query(float *from, float *to, float *outValue, int *outFlag)
{
    *reinterpret_cast<float *>(outFlag) = 0.0f;
    *outValue = 0.0f;
    unsigned char result = 0;
    CClientExoApp *app = g_clientExoApp;
    if (!app)
        return 0;
    World *world = app->world;
    if (!world)
        return 0;

    hits.Clear(false);
    float value = -1.0f;
    for (unsigned i = 0; i < 8; ++i)
    {
        if (entries[i].occlusion >= 0.0f &&
            Vector3::Equals(&entries[i].from, reinterpret_cast<const Vector3 *>(from)) &&
            Vector3::Equals(&entries[i].to, reinterpret_cast<const Vector3 *>(to)))
        {
            value = entries[i].occlusion;
            break;
        }
    }
    int slot = -1;
    if (value < 0.0f)
    {
        for (unsigned i = 0; i < 8; ++i)
        {
            if (entries[i].occlusion < 0.0f)
            {
                *reinterpret_cast<__m128 *>(&entries[i].from) = *reinterpret_cast<const __m128 *>(from);
                *reinterpret_cast<__m128 *>(&entries[i].to) = *reinterpret_cast<const __m128 *>(to);
                slot = i;
                break;
            }
        }

        world->CollectRayHits(&hits, from, to, 0x1024, true);
        result = 1;
        unsigned count = hits.InlineSize();
        float total = 0.0f;
        ECBase::ECDynArray<float> distances(0);
        for (unsigned i = 0; i < count; ++i)
        {
            float factor = 0.0f;
            const Math::CollisionOutputParameter &hit = HitAt(hits, i);
            const unsigned flags = hit.collisionMask;
            if (static_cast<bool>((flags >> 2) & 1))
            {
                unsigned int id = hit.objectId;
                CCObject *object = app->GetObjectById(id);
                if (object && object->AsPlaceable())
                    factor = object->AsPlaceable()->occlusionFactor;
            }
            else if (static_cast<bool>((flags >> 12) & 1))
            {
                factor = static_cast<float>(hit.f30 / 45.0);
            }
            else if (static_cast<bool>((flags >> 5) & 1))
            {
                Math::Vector4f position;
                Vector3 &pos = *reinterpret_cast<Vector3 *>(&position);
                float xyz[] = {hit.point.x, hit.point.y, hit.point.z};
                bool duplicate = false;
                pos.CopyXYZ(xyz);
                factor = pos.Dot(pos);
                factor = sqrtf(factor);
                for (unsigned j = 0; j < DistanceCount(distances); ++j)
                {
                    if (fabs(factor - distances[j]) < 0.5f)
                    {
                        duplicate = true;
                        break;
                    }
                }
                distances.push_back(factor);
                if (!duplicate)
                {
                    factor = static_cast<float>(hit.f30 / 45.0);
                    unsigned int surface = hit.soundMaterial;
                    C2DASource *table = g_rules->gdaStore->FindTable(0x9c);
                    float multiplier;
                    if (table && table->GetFloatByRowId(surface, 0xae2b65f5, &multiplier))
                        factor = static_cast<float>(multiplier * static_cast<double>(0.01f) * factor);
                }
                else
                {
                    factor = 1.0f;
                }
            }
            total += (1.0f - total) * factor;
            if (total >= 1.0f)
                break;
        }
        float output = total < 1.0f ? total : 1.0f;
        *outValue = output;
        if (slot >= 0)
            entries[slot].occlusion = output;
    }
    else
    {
        *outValue = value;
    }
    return result;
}
