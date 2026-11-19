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

struct ScriptVariable { int d[5];   bool operator==(const ScriptVariable& o) const { return d[0] == o.d[0]; } bool operator<(const ScriptVariable& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x00702610 std::_Copy_backward_opt<ScriptVariable*>
void* g_0_0 = (void*)(ScriptVariable*(*)(ScriptVariable*,ScriptVariable*,ScriptVariable*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ScriptVariable*,ScriptVariable* >;
void* g_0_1 = (void*)(ScriptVariable*(*)(ScriptVariable*,ScriptVariable*,ScriptVariable*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ScriptVariable*,ScriptVariable*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(ScriptVariable*(*)(ScriptVariable*,ScriptVariable*,ScriptVariable*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ScriptVariable*,ScriptVariable*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(ScriptVariable*(*)(ScriptVariable*,ScriptVariable*,ScriptVariable*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ScriptVariable*,ScriptVariable*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(ScriptVariable*(*)(ScriptVariable*,ScriptVariable*,ScriptVariable*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<ScriptVariable*,ScriptVariable*,std::forward_iterator_tag >;
