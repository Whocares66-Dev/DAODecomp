#pragma once

#include "D3DDriver/ShaderParameter.h"
#include "ECBase/ECDynArray.h"

template <> inline ECBase::ECDynArray<D3DDriver::ShaderParameter>::~ECDynArray()
{
}
