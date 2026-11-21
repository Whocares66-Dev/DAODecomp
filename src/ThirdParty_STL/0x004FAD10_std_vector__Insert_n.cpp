#include <vector>
namespace Graphics {
struct MaterialStateEntry {
 char data[68];
 MaterialStateEntry();
 MaterialStateEntry(const MaterialStateEntry&);
 ~MaterialStateEntry();
 MaterialStateEntry& operator=(const MaterialStateEntry&);
 bool operator==(const MaterialStateEntry& o) const { return data[0] == o.data[0]; }
 bool operator<(const MaterialStateEntry& o) const { return data[0] < o.data[0]; }
};
}
extern template void std::_Destroy_range(Graphics::MaterialStateEntry*, Graphics::MaterialStateEntry*, std::allocator<Graphics::MaterialStateEntry>&, std::_Nonscalar_ptr_iterator_tag);
// FUNCTION: 0x004FAD10 std::vector<Graphics::MaterialStateEntry>::_Insert_n
template class std::vector<Graphics::MaterialStateEntry>;
