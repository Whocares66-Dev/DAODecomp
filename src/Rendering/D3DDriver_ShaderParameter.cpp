#include "D3DDriver/ShaderParameter.h"
#include <string.h>

#pragma function(memcpy)

template <> ECBase::ECDynArray<unsigned char>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<D3DDriver::ShaderMember>::ECDynArray(unsigned int count);

static __forceinline void CopyColumn(unsigned *dst, unsigned **source, unsigned column)
{
    dst[0] = (*source)[column];
    dst[1] = (*source)[column + 4];
    dst[2] = (*source)[column + 8];
    dst[3] = (*source)[column + 12];
}

// FUNCTION: 0x00872760 ECBase::ECDynArray<unsigned char>::operator=
template ECBase::ECDynArray<unsigned char> &ECBase::ECDynArray<unsigned char>::operator=(
    const ECBase::ECDynArray<unsigned char> &);

// FUNCTION: 0x00872780 ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=
template ECBase::ECDynArray<D3DDriver::ShaderMember> &ECBase::ECDynArray<D3DDriver::ShaderMember>::operator=(
    const ECBase::ECDynArray<D3DDriver::ShaderMember> &);

void EmitShaderParameterDestructor(D3DDriver::ShaderParameter *p)
{
    p->D3DDriver::ShaderParameter::~ShaderParameter();
}
