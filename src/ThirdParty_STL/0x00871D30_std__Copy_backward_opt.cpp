#include <vector>
#include <string>
#include <algorithm>
namespace D3DDriver { struct ShaderConstant { std::string name; int d[3]; unsigned char flag; }; }
// FUNCTION: 0x00871D30 std::_Copy_backward_opt<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*>
template D3DDriver::ShaderConstant* __cdecl std::_Copy_backward_opt(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
