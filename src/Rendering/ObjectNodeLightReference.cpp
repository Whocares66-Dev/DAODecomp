#include "Renderer/ObjectNodeLightReference.h"
#include "ECBase/ECDynArray.h"
#include "General/SafePointer.h"

// From
// src/Rendering/0x00463280_Renderer_ObjectNodeLightReference_ObjectNodeLightReference.cpp
namespace Renderer
{
// FUNCTION: 0x00463280
ObjectNodeLightReference::ObjectNodeLightReference(int p)
{
    unk18 = p;
}
} // namespace Renderer

// From
// src/Rendering/0x004632B0_Renderer_ObjectNodeLightReference_ObjectNodeLightReference.cpp
namespace Renderer
{
// FUNCTION: 0x004632B0
ObjectNodeLightReference::~ObjectNodeLightReference()
{
    unk18 = 0;
}
} // namespace Renderer

// FUNCTION: 0x00464960 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::RemoveAtSwap
template <>
void ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::RemoveAtSwap(unsigned int index)
{
    if (index < size())
    {
        *(begin() + index) = *(end() - 1);
        unsigned int n = size();
        resize(n - 1, General::SafePointer<Renderer::ObjectNodeLightReference>(0));
    }
}
