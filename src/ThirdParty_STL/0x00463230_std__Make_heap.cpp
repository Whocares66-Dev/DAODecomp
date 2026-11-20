// Candidate for 0x00463230 std::_Make_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>>.
// Standard-library heap helper: the VC8 header's predicate overload, element = a SafePointer (8 bytes, user copy ctor).
#include <algorithm>

namespace Renderer { class ObjectNodeLightReference; }

namespace General {
template<class T> class SafePointer {
public:
    SafePointer(const SafePointer& source);
    ~SafePointer() throw() {}
    T* ptr;
    int unk4;
};
}

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightRef;

struct LightRefPred {
    bool operator()(const LightRef& a, const LightRef& b) const;
};

// FUNCTION: 0x00463230 std::_Make_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>>
template void std::_Make_heap(LightRef*, LightRef*, LightRefPred, int*, LightRef*);
