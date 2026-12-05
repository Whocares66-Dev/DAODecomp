#include "Animation/KeyTrack.h"
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include "CRules.h"
#include <math.h>
#include <stdlib.h>
#include <xmmintrin.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/IRenderableNode.h"
#include <vector>
#include <algorithm>

namespace Animation
{
void __stdcall AddScaledVector3(void *dest, void *vec, float scale);
} // namespace Animation

// FUNCTION: 0x00466F10
template <> void *ECBase::ECDynArray<Graphics::IRenderableNode *>::GetAt(unsigned int index)
{
    if (index < size())
        return &std::vector<Graphics::IRenderableNode *>::operator[](index);
    return &s_default;
}

// FUNCTION: 0x00569410 ECBase::ECDynArray<Math::VectorUA4f>::GetAt
template <> inline __declspec(noinline) void *ECBase::ECDynArray<Math::VectorUA4f>::GetAt(unsigned int index)
{
    return index < size() ? &(*this)[index] : &s_default;
}

void *EmitVectorUA4fGetAt(ECBase::ECDynArray<Math::VectorUA4f> *arr, unsigned int index)
{
    return arr->GetAt(index);
}

// FUNCTION: 0x006EEB10
void __fastcall Vector_RemoveValue(std::vector<ECBase::ECString> *self, int, const ECBase::ECString *value)
{
    self->erase(std::remove(self->begin(), self->end(), *value), self->end());
}

// Member-function wrapper used by Animation_unit_02.cpp (folded in the exe with 0x008110F0).
void Animation::Animation::AddScaledVector3(void *dest, void *vec, float scale)
{
    ::Animation::AddScaledVector3(dest, vec, scale);
}
