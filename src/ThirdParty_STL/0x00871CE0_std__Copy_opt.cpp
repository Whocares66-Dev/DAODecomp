#include <string>
#include <algorithm>
namespace D3DDriver { struct ShaderConstant { std::string name; int unk1C, unk20, unk24; unsigned char unk28; }; }
// FUNCTION: 0x00871CE0 std::_Copy_opt
 template D3DDriver::ShaderConstant* __cdecl std::_Copy_opt<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::_Nonscalar_ptr_iterator_tag>(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::_Nonscalar_ptr_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
