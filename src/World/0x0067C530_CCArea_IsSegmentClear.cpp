#include <windows.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
#include "Graphics/ISceneInstance.h"  // verified class header (tools/adopt.py)

inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void* src = 0)
{
    if (src) {
        *this = src;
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

    bool IsSegmentClear(void* from, void* to);
};

// FUNCTION: 0x0067C530
bool CCArea::IsSegmentClear(void* from, void* to)
{
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            Math::CollisionOutputParameter out;
            // PhysicsScene::vf10 has an incomplete signature in the shared header.
            typedef bool (__thiscall *SegmentQuery)(Physics::PhysicsScene*, void*, void*, void*, int, int);
            if (!(*reinterpret_cast<SegmentQuery**>(ps))[4](ps, &out, from, to, 0x24, 0)) {
                return true;
            }
        }
    }
    return false;
}
