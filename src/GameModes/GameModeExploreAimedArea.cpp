#include "GameModeExplore.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "Geometry.h"
#include "IRoomLayout.h"
#include "Math/Sphere.h"

template <> std::vector<unsigned>::size_type std::vector<unsigned>::size() const;

extern const unsigned char DAT_00B593FC;

__forceinline Math::Sphere::~Sphere()
{
}

namespace Geometry
{
// 0x004EB3B0, also called by the scripting unit.
char InCone2D(const Math::Vector4f *point, float radius, const Math::Vector4f *origin, const Math::Vector4f *direction,
              float angle, float reach);
} // namespace Geometry

static __forceinline unsigned char IsInsideAimedArea(CCObject *object, CursorTarget &target)
{
    switch (target.shape)
    {
    case 1:
        return static_cast<unsigned char>(
            Geometry::WithinRadius2D(&object->position, object->PersonalSpace(), &target.center, target.size));
    case 2: {
        Math::Vector4f direction(-target.direction.x, -target.direction.y, -target.direction.z);
        return Geometry::InCone2D(&object->position, object->PersonalSpace(), &target.center, &direction, target.size,
                                  target.length);
    }
    default:
        return 0;
    }
}

// FUNCTION: 0x0070ABE0
int CursorTarget::GetAimTargetType()
{
    if (ability)
        return targetType;
    return scriptRequest;
}

__forceinline Math::Sphere::Sphere(const void *position, const void *extent)
{
    const Math::Vector4f &c = *static_cast<const Math::Vector4f *>(position);
    center.x = c.x;
    center.y = c.y;
    center.z = c.z;
    radius = *static_cast<const float *>(extent);
}

// FUNCTION: 0x00710B90
void GameModeExplore::MarkAimedArea()
{
    CCArea *area = g_clientExoApp->GetControlledCreatureArea();
    if (!area)
        return;

    unsigned id = cursorObject;
    World::RaycastHit *hit = cursorHit;
    bool valid = g_abilityTargeting.shape && (AimObjectValid(id, g_abilityTargeting.GetAimTargetType()) ||
                                              AimRecordValid(hit, g_abilityTargeting.GetAimTargetType()));

    ECBase::ECDynArray<unsigned> &ids = area->objectIds;
    for (unsigned i = 0; i < ids.size(); ++i)
    {
        CCObject *object = g_clientExoApp->GetObjectById(ids[i]);
        if (valid && object->objectType != DAT_00B593FC && IsInsideAimedArea(object, g_abilityTargeting))
        {
            if (object->unk42E == 1)
                continue;
            object->unk42E = 1;
        }
        else
        {
            if (!object->unk42E)
                continue;
            object->unk42E = 0;
        }
        object->UpdateGlow();
    }

    if (!valid)
        return;
    float radius = g_abilityTargeting.size;
    if (g_abilityTargeting.shape == 2)
        radius = g_abilityTargeting.length;
    float expanded = static_cast<float>(radius + 5.0);
    Math::Sphere sphere(&g_abilityTargeting.center, &expanded);
    IRoomLayout *room = reinterpret_cast<IRoomLayout *>(area->RoomAt(&g_abilityTargeting.center));
    if (!room)
        return;

    std::vector<CreatureTreeEntry> *entries = area->SpatialQuerySphere(reinterpret_cast<int>(&room->masks), &sphere);
    const unsigned count = entries->size();
    const CreatureTreeEntry *first = entries->size() ? &*entries->begin() : 0;
    for (unsigned i = 0; i < count; ++i)
    {
        CCCreature *object = first[i].creature;
        if (object && IsInsideAimedArea(object, g_abilityTargeting) && object->interactive &&
            object != g_clientExoApp->GetControlledCreature() && object->unk42E != 1)
        {
            object->unk42E = 1;
            object->UpdateGlow();
        }
    }
}