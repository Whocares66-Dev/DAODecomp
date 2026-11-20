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

namespace D3DDriver {
class ShaderParameter {
public:
    ShaderParameter(const ShaderParameter& source);
    int unk00;
    int str[6];
    int kind;
    unsigned registerIndex;
    unsigned registerCount;
    int unk28;
    std::vector<unsigned char> v2c;
    std::vector<int> v3c;
};
}
// FUNCTION: 0x008730B0 std::_Uninit_copy<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::allocator<D3DDriver::ShaderParameter>>
void* g0 = (void*)(D3DDriver::ShaderParameter*(*)(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::allocator<D3DDriver::ShaderParameter>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::allocator<D3DDriver::ShaderParameter> >;
