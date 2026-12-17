#pragma once
// Math::Float3: a ::Vector3 whose assignment copies x, y and z one by one (fld/fstp each). ::Vector3's own assignment
// is the implicit one (dword moves; Math/Vector3.h, Pathfinding/Waypoint.h), so members copied float by float by an
// implicit assignment are this type; its copy constructor is Vector3's (fld/fstp too), and it is passed wherever a
// Vector3 is taken (Vector3::Equals 0x004D4EB0 with Vector3::Zero(), SetVector3, the cutscene's stage vectors). The
// name is INFERRED. Evidence:
// - CutscenePlayer::BindRecord's copy constructor 0x007D7080 and assignment 0x007D7100 (three of them);
// - AreaEntry's copy constructor 0x0067BB80 and the copy and fill loops 0x0067A9E0, 0x0067BCA0 and 0x0067BD10;
// - Morph::NodeInfo's assignment 0x005693A0, and the Morph constructor 0x0056EB00, which builds the translation
//   (0, 0, 0) in place with the float constructor.
#include "Math/Vector3.h"

namespace Math
{

struct Float3 : public ::Vector3
{
    Float3()
    {
    }
    Float3(float x_, float y_, float z_) : ::Vector3(x_, y_, z_)
    {
    }
    Float3 &operator=(const Float3 &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        return *this;
    }
};

} // namespace Math
