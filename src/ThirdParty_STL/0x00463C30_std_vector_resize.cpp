#include <vector>
namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    void Reset();
    ~SafePointer() { Reset(); }
    int unk0;
    int unk4;
};
}
// FUNCTION: 0x00463C30 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::resize
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;
