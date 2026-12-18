#pragma once
// Math::VectorXYZ4f: a 16-byte, 16-aligned vector whose x, y and z are its value (positions, directions, colours:
// CCObject, CCCreature, the cameras, cutscenes, emitters, sound, wind, layouts, movement and pathfinding). The name is
// INFERRED: nothing in the exe names the type; it is the Vector4f-family form of a 3-vector. Known from the exe:
// - Its default constructor is trivial. With one that zeroes x, y and z, the constructors that leave such members
//   unwritten differ (MovementAnimController 0x00A69EC0: its five vectors; CContentRenderer_FMOD 0x005BE410: the
//   listener's three), as does CCModule::LoadCampaignCif 0x00604E30, whose vector local is only an out argument.
// - Its copy constructor copies x, y and z only, through x87: ArrivalPoint's copy constructor 0x006C53A0, never w.
// - Its assignment is an inline bare movaps (`v = o.v`), without Math::Vector4f's self check: MovementPath::SetStart
//   0x00A62990 and SetGoal 0x00A629C0 assign their members so. Writing `.v` copies by hand gives the same
//   instructions in another order; only an inline function gives the original's.
// - ::Vector3f has the same copy constructor and assignment; the two differ in the default constructor, which zeroes
//   x, y and z in Vector3f's case (0x00451950).
// INFERRED: that it derives from Math::Vector4f. It is one in layout and is passed where one is expected.
#include "Math/Vector4f.h"

namespace Math
{

class VectorXYZ4f : public Math::Vector4f
{
  public:
    inline VectorXYZ4f()
    {
    }
    inline VectorXYZ4f(float x_, float y_, float z_) : Math::Vector4f(x_, y_, z_)
    {
    }
    // x, y and z only: ArrivalPoint's copy constructor 0x006C53A0 copies the three through x87, never w.
    VectorXYZ4f(const VectorXYZ4f &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }
    VectorXYZ4f &operator=(const VectorXYZ4f &o)
    {
        v = o.v;
        return *this;
    }
    VectorXYZ4f &operator=(const Math::Vector4f &o)
    {
        v = o.v;
        return *this;
    }
};

} // namespace Math
