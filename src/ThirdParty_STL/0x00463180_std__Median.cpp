#include <algorithm>
namespace Renderer { class ObjectNodeLightReference; }
namespace General { template<class T> class SafePointer { public: T* ptr; void* unk4; }; }
typedef General::SafePointer<Renderer::ObjectNodeLightReference> Element;
struct Predicate { bool operator()(const Element&, const Element&) const; };
// FUNCTION: 0x00463180 std::_Median
template void std::_Median(Element*, Element*, Element*, Predicate);
