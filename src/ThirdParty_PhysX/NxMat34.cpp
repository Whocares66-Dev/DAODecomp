#include "PCH/PhysicsPCH.h"
#include "NxMat34.h"

// From src/ThirdParty_PhysX/0x00819920_NxMat34_operator.cpp
// FUNCTION: 0x00819920
inline __declspec(noinline) NxMat34 &NxMat34::operator=(const NxMat34 &src)
{
    memcpy(m, src.m, 36);
    t[0] = src.t[0];
    t[1] = src.t[1];
    t[2] = src.t[2];
    return *this;
}

NxMat34 &dao_emit_NxMat34_assign(NxMat34 *dst, const NxMat34 &src)
{
    return *dst = src;
}
