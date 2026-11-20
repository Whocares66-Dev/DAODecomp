#include <vector>

namespace Renderer { class ObjectNodeLightReference; }
namespace General {
template<class T> class SafePointer {
public:
    int unk0;
    int unk4;
    void Reset();
    ~SafePointer() { Reset(); }
};
}

// FUNCTION: 0x00462970 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::_Tidy
template class std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >;
