#include <algorithm>
namespace Graphics {
struct MaterialPassParameterLess {
    bool operator()(void* a, void* b) const;
};
}
// FUNCTION: 0x00503AF0 std::_Push_heap
 template void std::_Push_heap(void**, int, int, void*, Graphics::MaterialPassParameterLess);
