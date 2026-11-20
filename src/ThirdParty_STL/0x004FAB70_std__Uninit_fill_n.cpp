#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Graphics {
struct MaterialStateEntry {
    int data[17];
    MaterialStateEntry(const MaterialStateEntry& src);
    ~MaterialStateEntry();
};
}
// FUNCTION: 0x004FAB70 std::_Uninit_fill_n<Graphics::MaterialStateEntry*,unsigned int,Graphics::MaterialStateEntry,std::allocator<Graphics::MaterialStateEntry>>
void* force_it = (void*)(void(*)(Graphics::MaterialStateEntry*,unsigned int,const Graphics::MaterialStateEntry&,std::allocator<Graphics::MaterialStateEntry>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Graphics::MaterialStateEntry*,unsigned int,Graphics::MaterialStateEntry,std::allocator<Graphics::MaterialStateEntry> >;

