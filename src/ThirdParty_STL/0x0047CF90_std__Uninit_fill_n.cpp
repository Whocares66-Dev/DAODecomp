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

namespace OnlineFeatures {
struct Achievement {
    int data[73];
    Achievement(const Achievement& other);
    ~Achievement();
};
}

// FUNCTION: 0x0047CF90 std::_Uninit_fill_n<OnlineFeatures::Achievement*,unsigned int,OnlineFeatures::Achievement>
void* g_0_0 = (void*)(void(*)(OnlineFeatures::Achievement*, unsigned int, const OnlineFeatures::Achievement&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineFeatures::Achievement*, unsigned int, OnlineFeatures::Achievement>;
void* g_0_1 = (void*)(void(*)(OnlineFeatures::Achievement*, unsigned int, const OnlineFeatures::Achievement&, std::allocator<OnlineFeatures::Achievement>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<OnlineFeatures::Achievement*, unsigned int, OnlineFeatures::Achievement, std::allocator<OnlineFeatures::Achievement> >;
