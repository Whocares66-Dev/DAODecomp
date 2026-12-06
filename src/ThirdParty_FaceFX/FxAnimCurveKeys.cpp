#include <new>
#include "OC3Ent/Face/FxAnimCurve.h"
#include "OC3Ent/Face/FxArchive.h"

namespace OC3Ent
{
namespace Face
{
template <> FxArray<FxAnimCurve::Key>::FxArray(const FxArray &other);

// The executable shares this constructor body with NXU::NxJointLimitSoftDesc.
// FUNCTION: 0x00A1C570
FxAnimCurve::Key::Key()
{
    time = 0.0f;
    userData = 0;
    value = 0.0f;
    inSlope = 0.0f;
    outSlope = 0.0f;
}
// FUNCTION: 0x00A1C590
FxAnimCurve::Key::Key(float position, float v, float in, float out)
{
    time = position;
    userData = 0;
    value = v;
    inSlope = in;
    outSlope = out;
}
// FUNCTION: 0x00A1C5C0
FxAnimCurve::Key::Key(const Key &other)
    : time(other.time), value(other.value), inSlope(other.inSlope), outSlope(other.outSlope), userData(other.userData)
{
}
// FUNCTION: 0x00A1C5F0
FxAnimCurve::Key &FxAnimCurve::Key::operator=(const Key &other)
{
    if (this != &other)
    {
        time = other.time;
        value = other.value;
        inSlope = other.inSlope;
        outSlope = other.outSlope;
        userData = other.userData;
    }
    return *this;
}
// FUNCTION: 0x00A1C620
FxArchive &FUN_00A1C620(FxArchive &arc, float *values)
{
    VersionSlot version;
    version.raw = 0;
    arc.operator<<(version.value);
    arc.operator<<(values[0]).operator<<(values[1]).operator<<(values[2]).operator<<(values[3]);
    return arc;
}

// Folded with Stub::NoOp at 0x005BDCF0.
FxAnimCurve::Key::~Key()
{
}

} // namespace Face
} // namespace OC3Ent
