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

namespace D3DDriver { struct ShaderMember { int d[7];   bool operator==(const ShaderMember& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderMember& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x008715A0 std::_Copy_backward_opt<D3DDriver::ShaderMember*>
void* g_0_0 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<D3DDriver::ShaderMember*,D3DDriver::ShaderMember* >;
void* g_0_1 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_backward_opt<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,std::forward_iterator_tag >;
