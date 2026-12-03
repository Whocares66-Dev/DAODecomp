#pragma once

#include "D3DDriver/ShaderParameter.h"
#include "ECBase/ECDynArray.h"

namespace D3DDriver
{
class ShaderConstant;
}

template <> inline ECBase::ECDynArray<D3DDriver::ShaderConstant>::~ECDynArray()
{
}

template <> inline ECBase::ECDynArray<D3DDriver::ShaderParameter>::~ECDynArray()
{
}
