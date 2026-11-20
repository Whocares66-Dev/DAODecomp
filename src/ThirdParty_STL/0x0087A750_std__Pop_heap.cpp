#include <algorithm>
#include <string>
#include <functional>
class D3DDriver { public: struct ShaderConstant { std::string name; int a,b,c; bool d; bool operator<(const ShaderConstant&) const; }; };
// FUNCTION: 0x0087A750 std::_Pop_heap
template void std::_Pop_heap(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant, std::less<D3DDriver::ShaderConstant>, int*);
