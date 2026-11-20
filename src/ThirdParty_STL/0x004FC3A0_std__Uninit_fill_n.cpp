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

namespace General {
struct SafePointer {
    int data[2];
    SafePointer(const SafePointer& other);
    ~SafePointer();
};
}
// FUNCTION: 0x004FC3A0 std::_Uninit_fill_n<General::SafePointer>
void* g_0_0 = (void*)(void(*)(General::SafePointer*,unsigned int,const General::SafePointer&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<General::SafePointer*,unsigned int,General::SafePointer>;
void* g_0_1 = (void*)(void(*)(General::SafePointer*,unsigned int,const General::SafePointer&,std::allocator<General::SafePointer>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<General::SafePointer*,unsigned int,General::SafePointer,std::allocator<General::SafePointer> >;
