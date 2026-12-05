#include "PCH/AnimationPCH.h"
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

// Identical 60B body to ::Animation::AddScaledVector3 (0x008110F0) so /OPT:ICF folds them together.
void Animation::Animation::AddScaledVector3(void *dest, void *vec, float scale)
{
    const Math::Vector4f &source = *static_cast<const Math::Vector4f *>(vec);
    Math::Vector4f scaled(source.x * scale, source.y * scale, source.z * scale);
    Math::Vector4f *destination = static_cast<Math::Vector4f *>(dest);
    destination->v = _mm_add_ps(destination->v, scaled.v);
}
