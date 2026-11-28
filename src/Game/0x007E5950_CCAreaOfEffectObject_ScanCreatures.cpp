#include "CCAreaOfEffectObject.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CGameObjectArray.h"
#include "Geometry.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <intrin.h>

extern bool DAT_00B59409;

// FUNCTION: 0x007E5950
void CCAreaOfEffectObject::ScanCreatures(const Math::Vector4f *from, const Math::Vector4f *to)
{
    struct
    {
        union {
            unsigned int present;
            float minX;
        };
        CGameObject *object;
        unsigned int effectId;
    } scan;

    if (!GetArea())
        return;

    Math::Vector4f destination;
    Math::Vector4f fromOffset;
    Math::Vector4f sum;
    Math::Vector4f currentOffset;
    Math::Vector4f saved;
    Math::Vector4f stationaryOffset;
    Math::Vector4f segmentOffset;
    Math::Vector4f nearestStorage;

    if (to)
        destination.v = to->v;
    else
        destination.v = position.v;

    ECBase::ECDynArray<unsigned int> *list = &GetArea()->objectIds;
    scan.minX = destination.x;
    CGameObjectArray *objects = g_clientExoApp->objectArray;
    unsigned int start = 0;
    float maxX = scan.minX;
    if (from)
    {
        scan.minX = from->x > destination.x ? destination.x : from->x;
        maxX = from->x < destination.x ? destination.x : from->x;
    }
    GetArea()->FindObjectIndexByX(&start, (float)(scan.minX - radius - 0.5));

    for (unsigned int i = start; i < list->size(); ++i)
    {
        if (objects->GetGameObject((*list)[i], reinterpret_cast<int *>(&scan.object)) == DAT_00B59409 &&
            scan.object->vf18() && (unsigned char)reinterpret_cast<CCObject *>(scan.object->vf18())->IsActive() &&
            !reinterpret_cast<CCObject *>(scan.object->vf18())->ForScript_IsDead())
        {
            if (scan.object->typeId == 6)
            {
                CCCreature *creature = scan.object->GetCreature();
                scan.present = CGameObject_data.Get();
                scan.present = creature->triggerSet.VectorContains(scan.present);

                int inside;
                if (shape == 'S')
                {
                    if (from)
                    {
                        sum.v = _mm_add_ps(creature->position.v, destination.v);
                        const Math::Vector4f *nearest =
                            Geometry::NearestPointOnSegment(&nearestStorage, &destination, from, &sum);
                        saved.v = creature->position.v;
                        __m128 point = nearest->v;
                        segmentOffset.v = _mm_sub_ps(saved.v, point);

                        if (Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(&segmentOffset)) <= radius)
                        {
                            fromOffset.v = _mm_sub_ps(saved.v, from->v);
                            if (Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(&fromOffset)) > radius &&
                                !scan.present)
                            {
                                scan.present = 1;
                                scan.effectId = CGameObject_data.Get();
                                creature->triggerSet.FindOrAppend(scan.effectId);
                                CCObject::RaiseEnterOrExitEvent(1, creatorId, creature->CGameObject_data.Get(),
                                                                reinterpret_cast<void *>(abilityId), 0);
                            }
                        }
                        __m128 previous = from->v;
                        _ReadWriteBarrier();
                        currentOffset.v = _mm_sub_ps(creature->position.v, previous);
                        inside = Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(&currentOffset)) <= radius;
                    }
                    else
                    {
                        stationaryOffset.v = _mm_sub_ps(creature->position.v, destination.v);
                        inside = Vector3::Magnitude(*reinterpret_cast<const Vector3 *>(&stationaryOffset)) <= radius;
                        if (inside)
                            _ReadWriteBarrier();
                    }
                }
                else
                {
                    inside = ContainsPoint(&creature->position.x);
                    if (inside == 1)
                        _ReadWriteBarrier();
                }

                if (inside == 1)
                {
                    if (!scan.present)
                    {
                        scan.effectId = CGameObject_data.Get();
                        creature->triggerSet.FindOrAppend(scan.effectId);
                        if (!creature->IsInConversation())
                            CCObject::RaiseEnterOrExitEvent(1, creatorId, creature->CGameObject_data.Get(),
                                                            reinterpret_cast<void *>(abilityId), 0);
                    }
                    continue;
                }
                else if (scan.present)
                {
                    scan.effectId = CGameObject_data.Get();
                    creature->triggerSet.RemoveValue(scan.effectId);
                    CCObject::RaiseEnterOrExitEvent(0, creatorId, creature->CGameObject_data.Get(),
                                                    reinterpret_cast<void *>(abilityId), 0);
                }
            }
            if (reinterpret_cast<CCObject *>(scan.object->vf18())->position.x - maxX > radius)
                return;
        }
    }
}
