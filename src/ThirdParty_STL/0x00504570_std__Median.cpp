#include <algorithm>
namespace Graphics {
struct MaterialPassParameterLess {
    bool operator()(void* a, void* b) const;
};
}
// FUNCTION: 0x00504570 std::_Median<void**,Graphics::MaterialPassParameterLess>
template void std::_Median<void**, Graphics::MaterialPassParameterLess>(void**, void**, void**, Graphics::MaterialPassParameterLess);
