#include "Renderer/ObjectNodeLightReference.h"  // verified class header (tools/adopt.py)
namespace General {
template<class T> struct SafePointer {
    int pad[2];
    SafePointer(void* target);
    ~SafePointer() { Reset(); }
    void Reset();
    Renderer::ObjectNodeLightReference* Get();
};
}

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace Renderer {
template<class T> struct VectorAtOrEmpty {
    static T s_default;
};
}

namespace std {
template<> struct vector<General::SafePointer<Renderer::ObjectNodeLightReference> > {
    typedef General::SafePointer<Renderer::ObjectNodeLightReference> T;
    int pad;
    T* first;
    T* last;
    T* end;
    void push_back(const T& v);
    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T& operator[](unsigned pos) {
        if (!(pos < size())) _invalid_parameter_noinfo();
        return first[pos];
    }
};
}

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
