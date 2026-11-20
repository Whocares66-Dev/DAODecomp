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
struct ShaderParameter {
    virtual void vf() {}
    int data[18];
    ShaderParameter(const ShaderParameter& source);
    virtual ~ShaderParameter() {}
};
}

// FUNCTION: 0x00873270 std::_Uninit_fill_n<D3DDriver::ShaderParameter*>
void* g_0_0 = (void*)(void(*)(D3DDriver::ShaderParameter*, unsigned int, const D3DDriver::ShaderParameter&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<D3DDriver::ShaderParameter*, unsigned int, D3DDriver::ShaderParameter>;
void* g_0_1 = (void*)(void(*)(D3DDriver::ShaderParameter*, unsigned int, const D3DDriver::ShaderParameter&, std::allocator<D3DDriver::ShaderParameter>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<D3DDriver::ShaderParameter*, unsigned int, D3DDriver::ShaderParameter, std::allocator<D3DDriver::ShaderParameter> >;
void* g_0_2 = (void*)(void(*)(D3DDriver::ShaderParameter*, unsigned int, const D3DDriver::ShaderParameter&, std::_Scalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<D3DDriver::ShaderParameter*, unsigned int, D3DDriver::ShaderParameter>;
void* g_0_3 = (void*)(void(*)(D3DDriver::ShaderParameter*, unsigned int, const D3DDriver::ShaderParameter&, std::allocator<D3DDriver::ShaderParameter>&, std::_Scalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<D3DDriver::ShaderParameter*, unsigned int, D3DDriver::ShaderParameter, std::allocator<D3DDriver::ShaderParameter> >;
