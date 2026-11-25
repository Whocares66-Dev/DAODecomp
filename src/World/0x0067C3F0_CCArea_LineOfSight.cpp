#include "CCArea.h"
#include "CCPlaceable.h"
#include "CClientExoApp.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "Graphics/ISceneInstance.h"
#include "Physics/IPhysicsScene.h"

// The destructor is inline and empty in the exe's callers (no call after the local's scope; out-of-line copy 0x0069F740).
inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

// FUNCTION: 0x0067C3F0
unsigned char CCArea::LineOfSight(void* from, void* to, Math::Vector4f* out, int ignoreId, int flags)
{
    int result = 0;
    if (scene != 0) {
        Physics::IPhysicsScene* ps = static_cast<Physics::IPhysicsScene*>(scene->GetPhysicsScene(0));
        if (ps != 0) {
            Math::CollisionOutputParameter co;
            if (ps->RaycastClosestSegment((Physics::RaycastResult*)&co, (const float*)from, (const float*)to, flags, 0)) {
                bool ok = true;
                if (co.i20 & 4) {
                    if (co.i28 == ignoreId) {
                        ok = false;
                    } else {
                        CCPlaceable* p = g_clientExoApp->GetPlaceableById(co.i28);
                        if (p != 0 && !(unsigned char)p->BlocksSight()) ok = false;
                    }
                }
                if (ok) {
                    result = 3;
                    if (out != 0) {
                        Math::Vector4f tmp;
                        Vector3 src;
                        src.x = co.point.x;
                        src.y = co.point.y;
                        src.z = co.point.z;
                        reinterpret_cast<Vector3*>(&tmp)->CopyXYZ(&src);
                        out->v = tmp.v;
                    }
                }
            }
        }
    }
    return result == 0;
}
