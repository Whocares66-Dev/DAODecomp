#include "PCH/AudioPCH.h"
#include "SoundOcclusionCache.h"
#include "CClientExoApp.h"
#include "CCPlaceable.h"
#include "CRules.h"
#include "World.h"

extern CRules *g_rules;

// IAreaLayout emits the count constructor (0x005D1DA0), World emits Clear (0x006496C0).
extern template ECBase::ECDynArray<Math::CollisionOutputParameter>::ECDynArray(unsigned int);
extern template void ECBase::ECDynArray<Math::CollisionOutputParameter>::Clear(bool);

// FUNCTION: 0x00A2C560
void SoundOcclusionCache::Invalidate()
{
    for (unsigned i = 0; i < 8; ++i)
        entries[i].occlusion = -1.0f;
}

// FUNCTION: 0x00A2C5A0
SoundOcclusionCache::SoundOcclusionCache() : hits(0)
{
    unk0 = 0.0f;
    hits.Reserve(48);
}

// Vector3::Equals compares only the xyz components of the aligned endpoints.
static inline bool SamePosition(const Math::Vector4f &a, const Math::Vector4f &b)
{
    return Vector3::Equals(reinterpret_cast<const Vector3 *>(&a), reinterpret_cast<const Vector3 *>(&b));
}

// FUNCTION: 0x00A2C700
unsigned char SoundOcclusionCache::Query(const Math::Vector4f *from, const Math::Vector4f *to, float *outOcclusion,
                                         float *outReverb)
{
    *outReverb = 0.0f;
    *outOcclusion = 0.0f;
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
        if (entries[i].occlusion >= 0.0f && SamePosition(entries[i].from, *from) && SamePosition(entries[i].to, *to))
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
                entries[i].from.v = from->v;
                entries[i].to.v = to->v;
                slot = i;
                break;
            }
        }

        world->CollectRayHits(&hits, &from->x, &to->x, 0x1024, true);
        result = 1;
        unsigned count = hits.InlineSize();
        float total = 0.0f;
        ECBase::ECDynArray<float> distances(0);
        for (unsigned i = 0; i < count; ++i)
        {
            float factor = 0.0f;
            const Math::CollisionOutputParameter &hit = hits[i];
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
                Vector3 point(hit.point.x, hit.point.y, hit.point.z);
                bool duplicate = false;
                position.CopyXYZ(&point);
                factor = position.x * position.x + position.y * position.y + position.z * position.z;
                factor = sqrtf(factor);
                for (unsigned j = 0; j < distances.size(); ++j)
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
        *outOcclusion = output;
        if (slot >= 0)
            entries[slot].occlusion = output;
    }
    else
    {
        *outOcclusion = value;
    }
    return result;
}
