#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
// Controller headers depend on NxPhysics.h types being defined first.
#include <NxBoxController.h>
#include <NxCapsuleController.h>

namespace
{
struct NxUserAllocatorInstantiator : public NxUserAllocator
{
    virtual void *mallocDEBUG(size_t, const char *, int)
    {
        return 0;
    }
    virtual void *malloc(size_t)
    {
        return 0;
    }
    virtual void *realloc(void *, size_t)
    {
        return 0;
    }
    virtual void free(void *)
    {
    }
};

struct NxUserRaycastReportInstantiator : public NxUserRaycastReport
{
    NxUserRaycastReportInstantiator()
    {
    }
    virtual ~NxUserRaycastReportInstantiator()
    {
    }
    virtual bool onHit(const NxRaycastHit &)
    {
        return false;
    }
};

struct NxJointDescInstantiator : public NxJointDesc
{
    NxJointDescInstantiator() : NxJointDesc(NX_JOINT_PRISMATIC)
    {
    }
};

struct NxEffectorDescInstantiator : public NxEffectorDesc
{
    NxEffectorDescInstantiator() : NxEffectorDesc(NX_EFFECTOR_SPRING_AND_DAMPER)
    {
    }
};
} // namespace

// FUNCTION: 0x00818770 NxUserAllocator::mallocDEBUG
// FUNCTION: 0x00818790 NxUserAllocator::malloc
// FUNCTION: 0x00820EE0 NxControllerDesc::isValid
// FUNCTION: 0x00820F70 NxBoxControllerDesc::setToDefault
// FUNCTION: 0x00821990 NxCapsuleControllerDesc::isValid
// FUNCTION: 0x008219F0 NxBoxControllerDesc::isValid
// FUNCTION: 0x008221F0 NxUserRaycastReport::`scalar deleting destructor'
// FUNCTION: 0x008316D0 NxJointDesc::setToDefault
// FUNCTION: 0x00833670 NxJointDesc::`scalar deleting destructor'
// FUNCTION: 0x00837750 NxEffectorDesc::setToDefault
void InstantiatePhysXInlineMethods()
{
    NxUserAllocatorInstantiator allocator;
    NxUserRaycastReportInstantiator raycastReport;
    NxJointDescInstantiator jointDesc;
    NxEffectorDescInstantiator effectorDesc;
    NxBoxControllerDesc boxDesc;
    NxCapsuleControllerDesc capsuleDesc;
    boxDesc.setToDefault();
    (void)boxDesc.isValid();
    (void)capsuleDesc.isValid();
    jointDesc.setToDefault();
    effectorDesc.setToDefault();
}
