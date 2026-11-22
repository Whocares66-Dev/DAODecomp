#include <windows.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src)
{
    if (src) {
        const CollisionOutputParameter& s = *static_cast<const CollisionOutputParameter*>(src);
        unk4 = s.unk4;
        f8 = s.f8; fC = s.fC; f10 = s.f10;
        f14 = s.f14; f18 = s.f18; f1C = s.f1C;
        i20 = s.i20; i24 = s.i24; i28 = s.i28; i2C = s.i2C;
        f30 = s.f30; i34 = s.i34; i38 = s.i38; i3C = s.i3C;
    } else {
        f8 = 0.0f;
        fC = 0.0f;
        i3C = 0;
        f10 = 0.0f;
        i20 = 0;
        f14 = 0.0f;
        i24 = 0;
        f18 = 0.0f;
        i28 = -1;
        i2C = 0;
        f1C = 1.0f;
        const_cast<int&>(unk4) = 0;
        i34 = -1;
        i38 = -1;
        f30 = 0.0f;
    }
}

class CCArea {
public:
    int pad0[0x62C / 4];
    Graphics::ISceneInstance* scene;

    bool IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures);
};

class __declspec(align(16)) SegPoint {
public:
    float x;
    float y;
    float z;
    float w;
};

__forceinline void CopyPoint(SegPoint* d, void* s) {
    d->x = ((float*)s)[0];
    d->y = ((float*)s)[1];
    d->z = ((float*)s)[2];
}

// FUNCTION: 0x0067CFA0
bool CCArea::IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures)
{
    static const double s_segmentHeightOffset = 0.5000009999999975;
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            SegPoint pts[2];
            SegPoint& a = pts[0];
            SegPoint& b = pts[1];
            a.x = ((float*)from)[0];
            a.y = ((float*)from)[1];
            a.z = ((float*)from)[2];
            b.x = ((float*)to)[0];
            b.y = ((float*)to)[1];
            b.z = ((float*)to)[2];
            a.z = (float)(a.z + s_segmentHeightOffset);
            b.z = (float)(b.z + s_segmentHeightOffset);
            unsigned int mask = 0x2011124;
            if (!excludeCreatures) {
                mask = 0x2011134;
            }
            Math::CollisionOutputParameter out(0);
            if (!reinterpret_cast<bool (__thiscall*)(Physics::PhysicsScene*, void*, void*, void*, int, int)>((*reinterpret_cast<void***>(ps))[4])(ps, &out, &b, &a, mask, 0)) {
                return true;
            }
            if ((out.i20 & 0x10) != 0 && out.i28 == **(int**)((char*)controller + 0x10)) {
                return true;
            }
        }
    }
    return false;
}
