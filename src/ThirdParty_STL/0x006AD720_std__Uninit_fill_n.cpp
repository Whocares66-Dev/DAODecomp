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

struct TintBlock { int data[47]; TintBlock(const TintBlock& other); ~TintBlock(); };
// FUNCTION: 0x006AD720 std::_Uninit_fill_n<TintBlock*,unsigned int,TintBlock,std::allocator<TintBlock>>
void* g_0_0 = (void*)(void(*)(TintBlock*,unsigned int,const TintBlock&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<TintBlock*,unsigned int,TintBlock>;
void* g_0_1 = (void*)(void(*)(TintBlock*,unsigned int,const TintBlock&,std::allocator<TintBlock>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<TintBlock*,unsigned int,TintBlock,std::allocator<TintBlock> >;
