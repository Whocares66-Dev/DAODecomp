#include <memory>
#include <algorithm>
namespace Graphics {
struct MaterialStateEntry {
    int data[17];
    MaterialStateEntry(const MaterialStateEntry&);
    ~MaterialStateEntry();
};
}
// FUNCTION: 0x004FAA60 std::_Uninit_copy<Graphics::MaterialStateEntry*,Graphics::MaterialStateEntry*,std::allocator<Graphics::MaterialStateEntry> >
template Graphics::MaterialStateEntry* std::_Uninit_copy(Graphics::MaterialStateEntry*, Graphics::MaterialStateEntry*, Graphics::MaterialStateEntry*, std::allocator<Graphics::MaterialStateEntry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

