#include <map>
#include <string>
#include <memory>
namespace Graphics {
struct MaterialStateEntry {
    char pad[0x14];
    std::map<int, int> values;
    char pad24[8];
    std::string name;
};
}
// FUNCTION: 0x004FAB00 std::_Destroy_range<Graphics::MaterialStateEntry*,std::allocator<Graphics::MaterialStateEntry>>
template void std::_Destroy_range(Graphics::MaterialStateEntry*, Graphics::MaterialStateEntry*, std::allocator<Graphics::MaterialStateEntry>&, std::_Nonscalar_ptr_iterator_tag);
