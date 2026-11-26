#include "ECBase/ECDynArray.h"
namespace Renderer { class ObjectNodeLightReference; }
#include "General/SafePointer.h"

// FUNCTION: 0x00464960 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::RemoveAtSwap
template<> void ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::RemoveAtSwap(unsigned int index)
{
    if (index < size()) {
        *(begin() + index) = *(end() - 1);
        unsigned int n = size();
        resize(n - 1, General::SafePointer<Renderer::ObjectNodeLightReference>(0));
    }
}
