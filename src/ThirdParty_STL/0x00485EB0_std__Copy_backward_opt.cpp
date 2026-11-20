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

namespace Online { struct DatedRecord { int d[37];  DatedRecord& operator=(const DatedRecord& o); bool operator==(const DatedRecord& o) const { return d[0] == o.d[0]; } bool operator<(const DatedRecord& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00485EB0 std::_Copy_backward_opt<Online::DatedRecord*>
void* g_0_0 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Online::DatedRecord*,Online::DatedRecord* >;
void* g_0_1 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Online::DatedRecord*,Online::DatedRecord*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Online::DatedRecord*,Online::DatedRecord*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Online::DatedRecord*,Online::DatedRecord*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(Online::DatedRecord*(*)(Online::DatedRecord*,Online::DatedRecord*,Online::DatedRecord*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<Online::DatedRecord*,Online::DatedRecord*,std::forward_iterator_tag >;
