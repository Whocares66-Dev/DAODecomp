#include "OC3Ent/Face/FxAnimCurve.h"
#include <new>

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A16840
void FUN_00A16840(FxAnimCurve::Key *p)
{
    new (p) FxAnimCurve::Key;
}

} // namespace Face
} // namespace OC3Ent
