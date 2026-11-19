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

struct MapLocationConnection { virtual void vf() {} int d[3];   bool operator==(const MapLocationConnection& o) const { return d[0] == o.d[0]; } bool operator<(const MapLocationConnection& o) const { return d[0] < o.d[0]; } }; 
// FUNCTION: 0x007F6A20 std::_Copy_backward_opt<MapLocationConnection*>
void* g_0_0 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection* >;
void* g_0_1 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(MapLocationConnection*(*)(MapLocationConnection*,MapLocationConnection*,MapLocationConnection*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<MapLocationConnection*,MapLocationConnection*,std::forward_iterator_tag >;
