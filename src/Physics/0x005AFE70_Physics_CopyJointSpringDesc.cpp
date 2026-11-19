// Candidate for 0x005AFE70 Physics::CopyJointSpringDesc.

namespace Physics {
void __stdcall CopyJointSpringDesc(float* dest, float* src);
}

// FUNCTION: 0x005AFE70
void __stdcall Physics::CopyJointSpringDesc(float* dest, float* src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
