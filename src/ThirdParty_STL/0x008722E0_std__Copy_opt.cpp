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

namespace D3DDriver { struct ShaderConstant { int d[11];  ShaderConstant& operator=(const ShaderConstant& o) { d[0] = o.d[0]; d[1] = o.d[1]; d[2] = o.d[2]; d[3] = o.d[3]; d[4] = o.d[4]; d[5] = o.d[5]; d[6] = o.d[6]; d[7] = o.d[7]; d[8] = o.d[8]; d[9] = o.d[9]; d[10] = o.d[10]; return *this; } bool operator==(const ShaderConstant& o) const { return d[0] == o.d[0]; } bool operator<(const ShaderConstant& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x008722E0 std::_Copy_opt<D3DDriver::ShaderConstant*>
void* g_0_0 = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant* >;
void* g_0_1 = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::random_access_iterator_tag >;
void* g_0_2 = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::random_access_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::random_access_iterator_tag >;
void* g_0_3 = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::forward_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::forward_iterator_tag >;
void* g_0_4 = (void*)(D3DDriver::ShaderConstant*(*)(D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::forward_iterator_tag,std::_Scalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*,std::forward_iterator_tag >;
