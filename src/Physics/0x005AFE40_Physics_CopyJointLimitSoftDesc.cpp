// Candidate for 0x005AFE40 Physics::CopyJointLimitSoftDesc. Check: python tools/daocheck.py <this file>

namespace Physics {
void __stdcall CopyJointLimitSoftDesc(float* dest, float* src);
}

// FUNCTION: 0x005AFE40
void __stdcall Physics::CopyJointLimitSoftDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}
