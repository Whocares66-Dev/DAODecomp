#pragma once
// Pathfinding::Waypoint: the element of Path::waypoints, a 12-byte 3-vector with
// its own member-wise assignment. INFERRED (name and type):
// - Path's unit (0x00A474A0..0x00A48570) instantiates _Copy_backward_opt
//   0x00A475C0, _Fill 0x00A476F0 and _Unchecked_move_backward 0x00A47750 for its
//   element, all copying x, y, z with fld/fstp: the element's operator= is
//   user-defined.
// - ::Vector3's assignment is the implicit one (dword moves): the integer
//   _Fill<Vector3> 0x0066CA50 and Object::GetSnapToPointPosition 0x00547E10,
//   Quaternion::RotateVector 0x004CB6D0, Vector3::RotateAboutAxis 0x0053DFA0 and
//   XMLToGff4Converter::ReadXMLJointD6 0x0059A400 all copy one so. The waypoint
//   is therefore another type; as with Pathfinding::Vector4f, it is a ::Vector3
//   in layout and is used as one.
#include "Math/Vector3.h"

namespace Pathfinding
{

struct Waypoint : public ::Vector3
{
    __forceinline Waypoint()
    {
    }
    __forceinline Waypoint(float x_, float y_, float z_) : ::Vector3(x_, y_, z_)
    {
    }
    __forceinline Waypoint &operator=(const Waypoint &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

} // namespace Pathfinding
