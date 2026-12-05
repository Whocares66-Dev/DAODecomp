// Bucket B ECDynArray instantiations for Renderer/Physics (0x0081EEB0..0x0086B9A0).

#include "PCH/CorePCH.h"

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "Renderer/FrameBufferFilter.h"

namespace Physics
{
template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
} // namespace Physics

using ECBase::ECDynArray;

// FrameBufferStage deletes its filters through this folded pointer-array
// implementation.
// FUNCTION: 0x0081EEB0
template <> inline __declspec(noinline) void ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll(bool release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        Renderer::FrameBufferFilter *filter = ElementAt(i);
        if (filter != 0)
        {
            delete filter;
        }
    }
    if (release)
    {
        clear();
        std::vector<Renderer::FrameBufferFilter *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}
extern __declspec(selectany) void (ECDynArray<Renderer::FrameBufferFilter *>::*const g_emit_FBFilterPtr_DeleteAll)(
    bool) = &ECDynArray<Renderer::FrameBufferFilter *>::DeleteAll;

// FUNCTION: 0x008227D0 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::At(unsigned int);

// FUNCTION: 0x00822800 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::At(unsigned int);

// FUNCTION: 0x00822830 ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::At(unsigned int);

// FUNCTION: 0x00822860 ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float>* >::At
template void *ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::At(unsigned int);

// FUNCTION: 0x008663A0 ECBase::ECDynArray<unsigned int >::VectorContains
template bool ECBase::ECDynArray<unsigned int>::VectorContains(const unsigned int &);

// FUNCTION: 0x0086B9A0 ECBase::ECDynArray<int>::Clear
template void ECBase::ECDynArray<int>::Clear(bool);
