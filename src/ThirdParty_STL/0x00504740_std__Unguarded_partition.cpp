#include <algorithm>
namespace Graphics {
struct MaterialPassParameterLess {
    bool operator()(void* a, void* b) const;
};
}
// FUNCTION: 0x00504740 std::_Unguarded_partition<void**,Graphics::MaterialPassParameterLess>
template std::pair<void**, void**> std::_Unguarded_partition(void**, void**, Graphics::MaterialPassParameterLess);
