#include <vector>
#include "Renderer/LightList.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "Renderer/ObjectNodeLightReference.h"

namespace Renderer {
class ObjectNodeLightReference;
}


namespace Renderer {
template<class T> struct VectorAtOrEmpty {
    static T s_default;
};
}


namespace Renderer {
template<class T> __forceinline T& AtOrEmpty(std::vector<T>& v, unsigned index) {
    if (index < v.size()) {
        return v[index];
    }
    return VectorAtOrEmpty<T>::s_default;
}
}


// FUNCTION: 0x004632D0
Renderer::LightList::~LightList() {
    score = 0;
    count = 0;
}

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0) {
}

// FUNCTION: 0x00464B50
void Renderer::LightList::Erase(int id)
{
    unsigned count = references.size();
    for (unsigned i = 0; i < count; ++i) {
        if (AtOrEmpty(references, i).Get()->unk18 == id) {
            AtOrEmpty(references, i) = 0;
            references.RemoveAtSwap(i);
            return;
        }
    }
}
