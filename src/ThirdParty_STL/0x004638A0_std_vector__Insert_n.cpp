#include <vector>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    T* p;
    void* link;
    SafePointer();
    SafePointer(const SafePointer&);
    ~SafePointer() { Reset(); }
    void Reset();
    SafePointer& operator=(const SafePointer&);
    bool operator==(const SafePointer& o) const { return p == o.p; }
    bool operator<(const SafePointer& o) const { return p < o.p; }
};
}
typedef General::SafePointer<Renderer::ObjectNodeLightReference> Elem;
// FUNCTION: 0x004638A0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::_Insert_n
template class std::vector<Elem>;
