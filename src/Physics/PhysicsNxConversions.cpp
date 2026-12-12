// The original translation unit of the object 0x00837640..0x00837A00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "Physics/PhysicsControllerHitReport.h"
#include "Math/Vector4f.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/MeshFootprint.h"
#include "Physics/NxConversions.h"

namespace Physics
{
// FUNCTION: 0x00837640
NxJointProjectionMode __cdecl ToNxJointProjectionMode(int *mode)
{
    int v = *mode;
    if (v == NX_JPM_NONE)
        return NX_JPM_NONE;
    if (v == NX_JPM_POINT_MINDIST)
        return NX_JPM_POINT_MINDIST;
    return v == NX_JPM_LINEAR_MINDIST ? NX_JPM_LINEAR_MINDIST : NX_JPM_NONE;
}

// FUNCTION: 0x00837670
NxD6JointMotion __cdecl ToNxD6JointMotion(int *motion)
{
    if (*motion == 0)
        return NX_D6JOINT_MOTION_LOCKED;
    if (*motion == 1)
        return NX_D6JOINT_MOTION_LIMITED;
    if (*motion == 2)
        return NX_D6JOINT_MOTION_FREE;
    return NX_D6JOINT_MOTION_FREE;
}

// FUNCTION: 0x00837690
int ToNxEnum(int *p)
{
    return *p;
}

// FUNCTION: 0x008376A0
NxHeightFieldAxis __cdecl ToNxHeightFieldAxis(int *axis)
{
    switch (*axis)
    {
    case 1:
        return NX_X;
    case 2:
        return NX_Y;
    case 3:
        return NX_Z;
    default:
        return NX_NOT_HEIGHTFIELD;
    }
}

// FUNCTION: 0x008376D0
NxHeightFieldAxis __cdecl ToNxControllerUpAxis(int *axis)
{
    switch (*axis)
    {
    case 0:
        return NX_Z;
    case 1:
        return NX_Y;
    case 2:
        return NX_Z;
    default:
        return NX_NOT_HEIGHTFIELD;
    }
}

// FUNCTION: 0x00837700
NxControllerAction __cdecl ToNxControllerAction(int *action)
{
    switch (*action)
    {
    case 0:
        return NX_ACTION_NONE;
    case 1:
        return NX_ACTION_PUSH;
    }
    return NX_ACTION_NONE;
}

// FUNCTION: 0x00837720
unsigned int __cdecl FromNxTriggerFlags(NxTriggerFlag *flags)
{
    unsigned int result = 0;
    const unsigned int value = *flags;
    if (value & NX_TRIGGER_ON_ENTER)
        result = 1;
    if (value & NX_TRIGGER_ON_STAY)
        result |= 2;
    if (value & NX_TRIGGER_ON_LEAVE)
        result |= 4;
    return result;
}

} // namespace Physics

// NxEffectorDesc's inline virtuals and NxSpringAndDamperEffectorDesc's vftable sit here, between
// FromNxTriggerFlags and Vector4f::Copy, though their only users in the exe are NxuStream2's (the
// unwind funclet 0x00AC7105 of 0x008C2C78, the vftable reference at 0x008C5D97): this object built a
// spring-and-damper effector descriptor in a function the link removed (/OPT:REF), and its COMDATs came
// first in link order. That function's body is not in the exe; this one stands for it.
// FUNCTION: 0x00837750 NxEffectorDesc::setToDefault
// FUNCTION: 0x00837760 NxEffectorDesc::~NxEffectorDesc
bool Emit_NxSpringAndDamperEffectorDesc()
{
    NxSpringAndDamperEffectorDesc desc;
    return desc.isValid();
}

// FUNCTION: 0x008377B0
Math::Vector4f *Math::Vector4f::Copy(Math::Vector4f *__restrict dst, const Math::Vector4f *__restrict src)
{
    memcpy(dst, src, sizeof *dst);
    return dst;
}

namespace Physics
{
// FUNCTION: 0x008377D0
ControllersHit __cdecl FromNxControllersHit(const NxControllersHit *hit)
{
    const ControllerHitReportBlock *first =
        static_cast<const ControllerHitReportBlock *>(hit->controller->getUserData());
    const ControllerHitReportBlock *second = static_cast<const ControllerHitReportBlock *>(hit->other->getUserData());
    ControllersHit result = {first->controller, second->controller};
    return result;
}

// FUNCTION: 0x00837820
NxJointLimitDesc __cdecl ToNxJointLimitDesc(const float *in)
{
    NxJointLimitDesc out;
    out.hardness = in[2];
    out.restitution = in[1];
    out.value = in[0];
    return out;
}

// FUNCTION: 0x00837840
NxJointDriveDesc __cdecl ToNxJointDriveDesc(const D6JointPrototype::Drive *in)
{
    NxJointDriveDesc out;
    out.spring = in->spring;
    out.driveType = in->type;
    out.damping = in->damping;
    out.forceLimit = in->forceLimit;
    return out;
}

// FUNCTION: 0x00837860
NxJointLimitSoftDesc __cdecl ToNxJointLimitSoftDesc(const D6JointPrototype::SoftLimit *in)
{
    NxJointLimitSoftDesc out;
    out.value = in->value;
    out.restitution = in->restitution;
    out.damping = in->damping;
    out.spring = in->spring;
    return out;
}

// FUNCTION: 0x00837880
// The engine's joint motor (JointMotor) as an NxMotorDesc.
NxMotorDesc __cdecl ToNxMotorDesc(const JointMotor *in)
{
    NxMotorDesc out;
    out.maxForce = in->maxForce;
    out.velTarget = in->velocity;
    out.freeSpin = in->freeSpin;
    return out;
}

// FUNCTION: 0x008378A0
NxMeshData __cdecl CopyNamedDesc(const MeshFootprint *s)
{
    NxMeshData dst;
    dst.verticesPosBegin = s->verticesPosBegin;
    dst.verticesNormalBegin = s->verticesNormalBegin;
    dst.verticesPosByteStride = s->verticesPosByteStride;
    dst.verticesNormalByteStride = s->verticesNormalByteStride;
    dst.maxVertices = s->maxVertices;
    dst.numVerticesPtr = s->numVerticesPtr;
    dst.indicesBegin = s->indicesBegin;
    dst.indicesByteStride = s->indicesByteStride;
    dst.maxIndices = s->maxIndices;
    dst.numIndicesPtr = s->numIndicesPtr;
    dst.parentIndicesBegin = s->parentIndicesBegin;
    dst.parentIndicesByteStride = s->parentIndicesByteStride;
    dst.maxParentIndices = s->maxParentIndices;
    dst.numParentIndicesPtr = s->numParentIndicesPtr;
    dst.flags = s->flags;
    if (s->name != 0)
    {
        char *buf = new char[strlen(s->name) + 1];
        dst.name = buf;
        if (buf != 0)
            strcpy(buf, s->name);
    }
    else
    {
        dst.name = 0;
    }
    return dst;
}

// FUNCTION: 0x00837970
ControllerShapeHit __cdecl FromNxControllerShapeHit(const NxControllerShapeHit *hit)
{
    const ControllerHitReportBlock *__restrict data =
        static_cast<const ControllerHitReportBlock *>(hit->controller->getUserData());
    ControllerShapeHit out;
    out.controller = data->controller;
    {
        Math::Vector4f pos;
        out.worldPos.simd = ToNxVec3FromDoubles(&pos, hit->worldPos)->v;
    }
    out.worldNormal = ToNxVec3(hit->worldNormal);
    out.dir = ToNxVec3(hit->dir);
    out.length = hit->length;
    return out;
}
} // namespace Physics
