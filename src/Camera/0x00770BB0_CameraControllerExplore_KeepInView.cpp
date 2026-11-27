#include "CameraControllerExplore.h"
#include "CCObject.h"
#include "EclipseGame.h"
#include "Math/Vector3.h"
#include "ECBase/ECDynArray.h"
#include <math.h>
#include <xmmintrin.h>

template<> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

struct RectI { int left, top, right, bottom; };
class WorldObject;
class Vec4;
unsigned char __cdecl IsObjectOnScreen(WorldObject* object, const Vec4* offset, int marginX, int marginY);

static __forceinline void AddVec4(Math::Vector4f& dst, const Math::Vector4f& rhs)
{
    *(__m128*)&dst = _mm_add_ps(*(__m128*)&dst, *(__m128*)&rhs);
}

// FUNCTION: 0x00770BB0
void CameraControllerExplore::KeepInView(CCObject* leader, std::vector<unsigned int>* partyList)
{
    static float s_keepInViewMarginFraction = 0.25f;
    if (panDragAnchor[0] != s_noPanDragPoint.x || panDragAnchor[1] != s_noPanDragPoint.y) {
        *(__m128*)&panOffset = _mm_add_ps(*(__m128*)&dragPanOffset, *(__m128*)&panOffset);
        ((volatile Math::Vector4f*)&dragPanOffset)->x = 0.0f;
        ((volatile Math::Vector4f*)&dragPanOffset)->y = 0.0f;
        ((volatile Math::Vector4f*)&dragPanOffset)->z = 0.0f;
        panDragAnchor[0] = s_noPanDragPoint.x;
        panDragAnchor[1] = s_noPanDragPoint.y;
    }
    struct Local { Math::Vector4f delta; Vector3 p; } local;
    *(__m128*)&local.delta = _mm_sub_ps(*(__m128*)&targetLastPosition, *(__m128*)&leader->position);
    local.delta.z = 0.0f;
    if (IsHostileTargetInCentre(leader, partyList)) {
        RectI rect;
        EclipseGame::Get()->GetClientRect(&rect);
        int marginX = 0;
        Vector3::ProjectOnto(&local.p, (const Vector3*)&local.delta, (const Vector3*)&flatRight);
        float len = sqrtf((local.p.x * local.p.x + local.p.y * local.p.y) + local.p.z * local.p.z);
        if (len > 0.0f) {
            marginX = (int)((float)rect.right * s_keepInViewMarginFraction);
        }
        int marginY = 0;
        Vector3::ProjectOnto(&local.p, (const Vector3*)&local.delta, (const Vector3*)&flatForward);
        len = sqrtf((local.p.x * local.p.x + local.p.y * local.p.y) + local.p.z * local.p.z);
        if (len > 0.0f) {
            marginY = (int)((float)rect.bottom * s_keepInViewMarginFraction);
        }
        ECBase::ECDynArray<unsigned int>& party = *reinterpret_cast<ECBase::ECDynArray<unsigned int>*>(partyList);
        unsigned int i = 0;
        if (partyList->size() > i) {
            do {
                if (*(char*)(party[i] + 4) != 0) {
                    if (!IsObjectOnScreen(*(WorldObject**)party[i], 0, marginX, marginY)) {
                        goto offscreen;
                    }
                }
                i = i + 1;
            } while (i < partyList->size());
        }
        goto add;
    }
offscreen:
    if (!ObjectScreenPosition(leader, 0)) {
add:
        AddVec4(panOffset, local.delta);
    }
    *(__m128*)&local.delta = _mm_sub_ps(*(__m128*)&focus, *(__m128*)&leader->position);
    local.delta.z = 0.0f;
    if ((float)(local.delta.x * local.delta.x + local.delta.y * local.delta.y + local.delta.z * local.delta.z) <
        (float)(panOffset.x * panOffset.x + panOffset.y * panOffset.y + panOffset.z * panOffset.z)) {
        *(__m128*)&panOffset = *(__m128*)&local.delta;
    }
}
