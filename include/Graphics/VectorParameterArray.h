#pragma once
#include "ECBase/ECDynArray.h"
#include "Math/VectorUA4f.h"

typedef ECBase::ECDynArray<Math::VectorUA4f> VectorParameterArray;

// Defined in Morph.cpp (0x00569410). ApplyPose calls this specialization
// for each component of the facial animation weights.
template <> Math::VectorUA4f *ECBase::ECDynArray<Math::VectorUA4f>::GetAt(unsigned int);
