#include <vector>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    T* p;
    void* unk4;
    void Reset();
    ~SafePointer() { Reset(); }
    SafePointer& operator=(const SafePointer&);
    bool operator==(const SafePointer& o) const { return p == o.p; }
    bool operator<(const SafePointer& o) const { return p < o.p; }
};
}
// FUNCTION: 0x004633C0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::erase
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;
