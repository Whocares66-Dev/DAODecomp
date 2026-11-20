#include <algorithm>
#include <string>
#include <functional>
class D3DDriver { public: struct ShaderConstant { std::string name; int a,b,c; char d; bool operator<(const ShaderConstant&) const; }; };
// FUNCTION: 0x0087A910 std::_Make_heap
 template void std::_Make_heap(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::less<D3DDriver::ShaderConstant>, int*, D3DDriver::ShaderConstant*);
