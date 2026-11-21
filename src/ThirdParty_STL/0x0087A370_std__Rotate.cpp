#include <algorithm>
#include <string>
namespace D3DDriver { struct ShaderConstant { std::string name; int a,b,c; char d; }; }
// FUNCTION: 0x0087A370 std::_Rotate<D3DDriver::ShaderConstant*,int,D3DDriver::ShaderConstant>
void (*force_it)(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, int*, D3DDriver::ShaderConstant*) = &std::_Rotate<D3DDriver::ShaderConstant*, int, D3DDriver::ShaderConstant>;
