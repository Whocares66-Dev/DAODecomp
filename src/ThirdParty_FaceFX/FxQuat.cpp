#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxArchive.h"
#include "OC3Ent/Face/FxQuat.h"
#include "OC3Ent/Face/FxVec3.h"

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A1C510
FxArchive &operator<<(FxArchive &arc, FxQuat &quat)
{
    return arc.operator<<(quat.w).operator<<(quat.x).operator<<(quat.y).operator<<(quat.z);
}

// FUNCTION: 0x00A1C540
FxArchive &operator<<(FxArchive &arc, FxVec3 &vector)
{
    return arc.operator<<(vector.x).operator<<(vector.y).operator<<(vector.z);
}

} // namespace Face
} // namespace OC3Ent
