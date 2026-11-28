#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

// Base virtual destructor of PhysX NxEffectorDesc: restores vftable pointer and
// returns.
namespace
{
struct NxEffectorDescInstantiator : public NxEffectorDesc
{
    NxEffectorDescInstantiator() : NxEffectorDesc(NX_EFFECTOR_SPRING_AND_DAMPER)
    {
    }
};
} // namespace

// FUNCTION: 0x00837760 NxEffectorDesc::~NxEffectorDesc
void Instantiate_NxEffectorDesc(NxEffectorDesc *p)
{
    NxEffectorDescInstantiator dummy;
    (void)dummy;
    p->~NxEffectorDesc();
}
