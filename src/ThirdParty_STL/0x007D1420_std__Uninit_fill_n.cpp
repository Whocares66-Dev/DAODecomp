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
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { int data[17]; ClipRecord(const ClipRecord&); ~ClipRecord(); };
}}}
using EC::Cutscene::Actor::ClipRecord;
// FUNCTION: 0x007D1420 std::_Uninit_fill_n<EC.Cutscene.Actor.ClipRecord*>
void* g_0_0 = (void*)(void(*)(ClipRecord*,unsigned int,const ClipRecord&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ClipRecord*,unsigned int,ClipRecord>;
void* g_0_1 = (void*)(void(*)(ClipRecord*,unsigned int,const ClipRecord&,std::allocator<ClipRecord>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ClipRecord*,unsigned int,ClipRecord,std::allocator<ClipRecord> >;
void* g_0_2 = (void*)(void(*)(ClipRecord*,unsigned int,const ClipRecord&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ClipRecord*,unsigned int,ClipRecord>;
void* g_0_3 = (void*)(void(*)(ClipRecord*,unsigned int,const ClipRecord&,std::allocator<ClipRecord>&,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<ClipRecord*,unsigned int,ClipRecord,std::allocator<ClipRecord> >;
