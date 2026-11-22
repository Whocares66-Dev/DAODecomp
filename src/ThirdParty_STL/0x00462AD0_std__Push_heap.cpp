#include <algorithm>
#include <vector>

// The recovered headers each carry a different partial vector declaration.
// Use the compiler's vector for the reference list and the recovered layout for nodes.
#define std NodeVectorDeclarations
#include "GraphicsStructures/ObjectNodeLight.h"
#undef std

namespace General { namespace ReferenceVectorDeclarations = ::std; }
#define std ReferenceVectorDeclarations
#include "General/SafePointerList.h"
#undef std

// Resolve the base inside Renderer to the full list declaration above.
namespace Renderer { namespace ReferenceListDeclarations = ::General; }
#define General ReferenceListDeclarations
#define std RendererVectorDeclarations
#include "Renderer/ObjectNodeLightReference.h"
#undef std
#undef General
template<class T>
void General::SafePointerList<T>::AddReference(void* reference, unsigned char weak) {
    list.push_back((unsigned int)reference);
    if (!weak) ++pad14;
}

template<class T>
void General::SafePointerList<T>::RemoveReference(void* reference, unsigned char weak) {
    std::vector<unsigned int>::iterator pos = std::find(list.begin(), list.end(), (unsigned int)reference);
    if (pos != list.end()) list.erase(pos);
    if (pad14) {
        if (!weak) --pad14;
        if (!pad14) delete this;
    }
}

namespace Renderer {
class LightList {
public:
    static bool __cdecl LightBefore(void* a, void* b);
};
}

bool __cdecl Renderer::LightList::LightBefore(void* a, void* b) {
    GraphicsStructures::ObjectNodeLight* pa = (GraphicsStructures::ObjectNodeLight*)a;
    GraphicsStructures::ObjectNodeLight* pb = (GraphicsStructures::ObjectNodeLight*)b;
    if (pa->priority == 1 && pb->priority == 0) {
        return true;
    }
    if (pa->priority != 0 || pb->priority != 1) {
        if (pa->version < pb->version) {
            return true;
        }
        if (pa->version <= pb->version && pa->score > pb->score) {
            return true;
        }
    }
    return false;
}

namespace General {
template<> class SafePointer<Renderer::ObjectNodeLightReference> {
    typedef Renderer::ObjectNodeLightReference T;
public:
    SafePointer(const SafePointer& source);
    SafePointer& operator=(const SafePointer& source);
    __declspec(noinline) T* Get() const throw();
    void Reset();
    ~SafePointer() { Reset(); }

private:
    T* ptr;
    unsigned char weak;
};


__declspec(noinline) Renderer::ObjectNodeLightReference* SafePointer<Renderer::ObjectNodeLightReference>::Get() const throw() {
    return ptr;
}
}

namespace General {
SafePointer<Renderer::ObjectNodeLightReference>& SafePointer<Renderer::ObjectNodeLightReference>::operator=(const SafePointer& source) {
    if (this != &source) {
        if (ptr) ptr->RemoveReference(this, weak);
        weak = source.weak;
        ptr = source.ptr;
        if (ptr) ptr->AddReference(this, weak);
    }
    return *this;
}

SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(const SafePointer& source) {
    if (this != &source) {
        weak = source.weak;
        ptr = source.ptr;
        if (ptr) ptr->AddReference(this, weak);
    }
}

void SafePointer<Renderer::ObjectNodeLightReference>::Reset() {
    if (ptr) ptr->RemoveReference(this, weak);
    ptr = 0;
}
}

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;



struct LightRefPred {
    __forceinline bool operator()(const LightRef& parent, const LightRef& value) const {
        return Renderer::LightList::LightBefore((GraphicsStructures::ObjectNodeLight*)parent.Get()->unk18, (GraphicsStructures::ObjectNodeLight*)value.Get()->unk18);
    }
};

// _Adjust_heap passes the predicate after the eight-byte SafePointer at 0x00462EAC.
// FUNCTION: 0x00462AD0 std::_Push_heap
template void std::_Push_heap(LightRef*, int, int, LightRef, LightRefPred);
