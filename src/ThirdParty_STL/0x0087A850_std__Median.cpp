#include <algorithm>
#include <functional>
namespace D3DDriver { struct ShaderConstant { int data[11]; bool operator<(const ShaderConstant&) const; }; }
// FUNCTION: 0x0087A850 std::_Median
template void std::_Median(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::less<D3DDriver::ShaderConstant>);
