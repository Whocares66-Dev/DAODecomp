#include <algorithm>
namespace Graphics {
struct MaterialPassParameterLess {
    bool operator()(void* a, void* b) const;
};
}
// FUNCTION: 0x00503C50 std::_Med3<void**,Graphics::MaterialPassParameterLess>
template void std::_Med3<void**, Graphics::MaterialPassParameterLess>(void**, void**, void**, Graphics::MaterialPassParameterLess);
