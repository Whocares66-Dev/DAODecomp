namespace Physics {
struct NxJointDriveDesc {
    unsigned int driveType;
    float spring;
    float damping;
    float forceLimit;
};
}

// FUNCTION: 0x00837840
void* __cdecl Physics_ToNxJointDriveDesc(void* out, void* in)
{
    Physics::NxJointDriveDesc* __restrict o = (Physics::NxJointDriveDesc*)out;
    Physics::NxJointDriveDesc* s = (Physics::NxJointDriveDesc*)in;
    o->spring = s->spring;
    o->driveType = s->driveType;
    o->damping = s->damping;
    o->forceLimit = s->forceLimit;
    return o;
}
