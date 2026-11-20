#include <algorithm>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    T* ptr;
    void* unk4;
    SafePointer(const SafePointer&);
    SafePointer& operator=(const SafePointer&);
    void Reset();
    ~SafePointer() { Reset(); }
    bool operator<(const SafePointer&) const;
};
}
typedef bool (*Predicate)(const General::SafePointer<Renderer::ObjectNodeLightReference>&, const General::SafePointer<Renderer::ObjectNodeLightReference>&);
typedef General::SafePointer<Renderer::ObjectNodeLightReference> Element;
// FUNCTION: 0x00463810 std::_Sort_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *>
template void std::_Sort_heap(Element*, Element*, Predicate);
