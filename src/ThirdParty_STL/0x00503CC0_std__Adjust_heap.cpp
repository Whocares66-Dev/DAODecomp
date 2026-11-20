#include <algorithm>
namespace Graphics {
struct MaterialPassParameterLess {
    bool operator()(void* a, void* b) const;
};
}
// FUNCTION: 0x00503CC0 std::_Adjust_heap
template void std::_Adjust_heap(void**, int, int, void*, Graphics::MaterialPassParameterLess);
