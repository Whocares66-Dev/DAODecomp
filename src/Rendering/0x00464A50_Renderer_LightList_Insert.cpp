#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace General {
template<class T> class SafePointer {
public:
    int pad[2];
    SafePointer(void* target);
    ~SafePointer() { Reset(); }
    void Reset();
    Renderer::ObjectNodeLightReference* Get();
};
}

namespace Renderer {
template<class T> struct VectorAtOrEmpty {
    static T s_default;
};
}

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;
template<> void std::vector<LightPointer>::push_back(const LightPointer&);

template<class T> __forceinline T& AtOrEmpty(std::vector<T>& v, unsigned index) {
    if (index < v.size()) {
        return v[index];
    }
    return Renderer::VectorAtOrEmpty<T>::s_default;
}

namespace Renderer {
class LightList {
public:
    int pad0[2];
    std::vector<General::SafePointer<ObjectNodeLightReference> > references;
    void Insert(int param_1);
};
}

// FUNCTION: 0x00464A50
void Renderer::LightList::Insert(int param_1) {
    bool found = false;
    unsigned n = references.size();
    for (unsigned i = 0; i < n; ++i) {
        if (found) {
            break;
        }
        if (AtOrEmpty(references, i).Get()->unk18 == param_1) {
            found = true;
        }
    }
    if (!found) {
        ObjectNodeLightReference* node = new ObjectNodeLightReference(param_1);
        General::SafePointer<ObjectNodeLightReference> tmp(node);
        references.push_back(tmp);
    }
}
