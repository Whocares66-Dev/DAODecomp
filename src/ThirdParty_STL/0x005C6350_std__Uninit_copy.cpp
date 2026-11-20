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
namespace SmartData { struct TokenPath { std::string text; int data[28]; ~TokenPath(); }; }
// FUNCTION: 0x005C6350 std::_Uninit_copy<SmartData::TokenPath*,SmartData::TokenPath*,std::allocator<SmartData::TokenPath>>
void* force_it = (void*)(SmartData::TokenPath*(*)(SmartData::TokenPath*, SmartData::TokenPath*, SmartData::TokenPath*, std::allocator<SmartData::TokenPath>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<SmartData::TokenPath*, SmartData::TokenPath*, std::allocator<SmartData::TokenPath>>;

