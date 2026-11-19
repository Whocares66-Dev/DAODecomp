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

namespace Animation { namespace ModelAnimationTree { struct Entry { int d[13];  Entry& operator=(const Entry&); bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } }; Entry& Entry::operator=(const Entry& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; d[11] = o.d[11]; d[12] = o.d[12]; return *this; } } }
// FUNCTION: 0x008120C0 std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*>
void* g_0_0 = (void*)(Animation::ModelAnimationTree::Entry*(*)(Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry* >;
void* g_0_1 = (void*)(Animation::ModelAnimationTree::Entry*(*)(Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Animation::ModelAnimationTree::Entry*(*)(Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Animation::ModelAnimationTree::Entry*(*)(Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Animation::ModelAnimationTree::Entry*(*)(Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Animation::ModelAnimationTree::Entry*,Animation::ModelAnimationTree::Entry*,std::forward_iterator_tag >;
