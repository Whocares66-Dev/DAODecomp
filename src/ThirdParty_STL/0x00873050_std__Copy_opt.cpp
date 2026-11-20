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
namespace D3DDriver { struct ShaderParameter { int d[19]; ShaderParameter& operator=(const ShaderParameter& o) { for (int i=0;i<19;++i) d[i]=o.d[i]; return *this; } bool operator==(const ShaderParameter& o) const { return d[0]==o.d[0]; } bool operator<(const ShaderParameter& o) const { return d[0]<o.d[0]; } }; }
// FUNCTION: 0x00873050 std::_Copy_opt<D3DDriver::ShaderParameter*>
void* g_0_0 = (void*)(D3DDriver::ShaderParameter*(*)(D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter* >;
void* g_0_1 = (void*)(D3DDriver::ShaderParameter*(*)(D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::random_access_iterator_tag,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Copy_opt<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::random_access_iterator_tag >;
