#pragma once

#include "D3DDriver/ShaderParameter.h"
#include "ECBase/ECDynArray.h"

namespace D3DDriver
{
class ShaderConstant;
}

template <> ECBase::ECDynArray<D3DDriver::ShaderConstant>::ECDynArray(unsigned int count);
template <> void std::vector<D3DDriver::ShaderConstant>::_Tidy() throw();
template <> void std::vector<D3DDriver::ShaderParameter>::_Tidy() throw();

template <> inline ECBase::ECDynArray<D3DDriver::ShaderConstant>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<D3DDriver::ShaderParameter>::~ECDynArray()
{
}
