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
// FUNCTION: 0x00871600 std::copy<D3DDriver::ShaderMember*>
void* g_0_0 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*))&std::copy<D3DDriver::ShaderMember*,D3DDriver::ShaderMember* >;
void* g_0_1 = (void*)(D3DDriver::ShaderMember*(*)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*))&stdext::unchecked_copy<D3DDriver::ShaderMember*,D3DDriver::ShaderMember* >;
