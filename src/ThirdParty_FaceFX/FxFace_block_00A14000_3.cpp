#include "NXU_NxJointLimitSoftDesc.h"
#include "OC3Ent/Face/FxAnimCurve.h"

inline void *operator new(unsigned int, void *p)
{
    return p;
}
void operator delete(void *, void *);

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A16840
void FUN_00A16840(FxAnimCurve::Key *p)
{
    new (p) NXU::NxJointLimitSoftDesc;
}

} // namespace Face
} // namespace OC3Ent
