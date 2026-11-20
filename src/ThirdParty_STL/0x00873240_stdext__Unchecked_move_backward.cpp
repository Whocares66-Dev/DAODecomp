#include <vector>
namespace D3DDriver { struct ShaderParameter { int d[3]; ShaderParameter& operator=(const ShaderParameter&); }; }
// FUNCTION: 0x00873240 stdext::_Unchecked_move_backward<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*>
D3DDriver::ShaderParameter* (*g0)(D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*) = &stdext::_Unchecked_move_backward<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*>;
