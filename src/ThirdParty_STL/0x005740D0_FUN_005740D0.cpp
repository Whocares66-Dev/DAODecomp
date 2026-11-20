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
class Resources { public: void* resource; void Assign(void*); Resources(const Resources&); ~Resources(); };
// FUNCTION: 0x005740D0 std::_Uninit_fill_n<Resources*>
void* g_0_0 = (void*)(void(*)(Resources*,unsigned int,const Resources&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Resources*,unsigned int,Resources>;
