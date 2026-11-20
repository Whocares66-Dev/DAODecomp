#include <vector>
#include <algorithm>
namespace D3DDriver { struct ShaderConstant { int data[11]; ShaderConstant(const ShaderConstant&); ~ShaderConstant(); }; }
// FUNCTION: 0x008726E0 stdext::_Unchecked_move_backward<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*>
D3DDriver::ShaderConstant* (*g_0_0)(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*) = &stdext::_Unchecked_move_backward<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*>;
