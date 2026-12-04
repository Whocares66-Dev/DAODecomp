#include <new>
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "Pathfinding/World.h"

extern CClientExoApp *g_clientExoApp;
using Math::Vector4f;
// The list-size accessor is out of line at this call site.
template __declspec(noinline) unsigned int std::list<unsigned>::size() const;

template <class T> static __forceinline T &RingElement(FixedArray<T> &values, unsigned index)
{
    return index >= values.Size() ? FixedArray<T>::s_default : values.Data()[index];
}

// Snapshot a computed corner and select the place slot for the following query.
template <bool ordered>
static __forceinline MeleeRing::Place *&StoreCornerAndGetPlace(FixedArray<MeleeRing::Place *> &places, unsigned index,
                                                               Vector4f &corner, const Vector4f &result)
{
    if (index >= places.Size())
    {
        if (ordered)
            _ReadWriteBarrier();
        corner.v = result.v;
        return FixedArray<MeleeRing::Place *>::s_default;
    }
    if (ordered)
        _ReadWriteBarrier();
    corner.v = result.v;
    return places.Data()[index];
}

// FUNCTION: 0x006AC510
void CCCreature::RefreshMeleeRing(unsigned int index)
{
    if (!visible)
    {
        for (unsigned i = 0; i < meleeRings.rings.size(); ++i)
            UpdateMeleeRingCentre(i);
    }
    unsigned firstIndex = index;
    MeleeRing *ring = meleeRings.At(firstIndex);
    bool refresh = ring->claimants.size() > 0 || static_cast<MeleeRing *volatile &>(ring)->updateAlways;
    if (refresh)
    {
        float facing = Vector3::SignedAngleBetween(&orientation, Vector3::UnitY());
        meleeRings.At(firstIndex)->MarkDisabledArc(facing);
        FixedArray<MeleeRing::Place *> &places = meleeRings.At(firstIndex)->places;
        unsigned count = places.Size();
        struct PerceivedBody
        {
            DefaultSet<int>::Iterator it;
            Vector4f position;
        };
        struct RingEndpoints
        {
            Vector4f high;
            Vector4f low;
        } endpoints;
        Vector4f &low = endpoints.low;
        {
            MeleeRing *current = meleeRings.At(index);
            struct
            {
                Vector4f centre, secondCorner, firstCorner, normalized;
            } geometry;
            Vector4f &centre = geometry.centre;
            centre.x = current->centre.x;
            centre.y = current->centre.y;
            centre.z = current->centre.z;
            Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
            float radius = meleeRings.At(index)->radius;
            Vector4f &high = endpoints.high;
            Vector4f &firstCorner = geometry.firstCorner;
            Vector4f &secondCorner = geometry.secondCorner;
            int area = areaId;
            if (!world->CircleClear(area, &centre, radius, false, false))
            {
                low.x = 0;
                low.y = 0;
                low.z = 0;
                high.x = 0;
                high.y = 0;
                high.z = 0;
                for (unsigned i = 0; i < count; ++i)
                {
                    if (!RingElement(places, i)->disabled)
                    {
                        unsigned corner = RingElement(places, i)->lowCorner;
                        current = meleeRings.At(index);
                        RingElement(current->corners, corner)->Add(&firstCorner, &current->centre);
                        corner = StoreCornerAndGetPlace<true>(places, i, low, firstCorner)->highCorner;
                        current = meleeRings.At(index);
                        RingElement(current->corners, corner)->Add(&secondCorner, &current->centre);
                        FixedArray<MeleeRing::Place *> *__restrict placesPtr = &places;
                        bool oob = i >= placesPtr->count;
                        int triangleArea = areaId;
                        high.v = secondCorner.v;
                        MeleeRing::Place *&place =
                            oob ? FixedArray<MeleeRing::Place *>::s_default : placesPtr->Data()[i];
                        place->nearOnly = !world->TriangleClear(triangleArea, &centre.x, &low, &high);
                    }
                }
            }
            else
            {
                meleeRings.At(index)->ClearNearOnly();
            }
            high.x = 0;
            high.y = 0;
            high.z = 0;
            low.x = 0;
            low.y = 0;
            low.z = 0;
            for (unsigned i = 0; i < count; ++i)
            {
                if (!RingElement(places, i)->disabled && !RingElement(places, i)->nearOnly)
                {
                    high.v = static_cast<Vector4f *>(
                                 meleeRings.At(index)->PlaceMiddle(&firstCorner, &RingElement(places, i)->lowCorner))
                                 ->v;
                    int heightArea = areaId;
                    high.z = world->GetCellHeight(heightArea, &high);
                    secondCorner.v = _mm_sub_ps(high.v, centre.v);
                    low.v = Vector3::Normalized(&geometry.normalized, &secondCorner)->v;
                    if (fabsf(Vector3::Elevation(reinterpret_cast<const Vector3 *>(&low))) > 60.0)
                        RingElement(places, i)->nearOnly = true;
                }
            }
        }
        // The triangle endpoints have gone out of use. Perception reuses both vector slots.
        typedef char PerceptionFits[sizeof(PerceivedBody) <= sizeof(RingEndpoints) ? 1 : -1];
        PerceivedBody &body = *new (&endpoints) PerceivedBody;
        int id = perceivedIds.Begin(body.it);
        body.position.x = 0;
        body.position.y = 0;
        body.position.z = 0;
        while (body.it.second == true && id != CGameObject_data.Get())
        {
            CCCreature *other = g_clientExoApp->GetCreatureById(id);
            if (other)
            {
                body.position.v = other->position.v;
                float space = other->PersonalSpace();
                meleeRings.At(index)->MarkPerceivedBody(id, body.position, space);
            }
            id = perceivedIds.Next(body.it);
        }
        body.~PerceivedBody();
    }
    else
    {
        meleeRings.At(firstIndex)->Clear();
    }
}
