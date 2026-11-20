#include <algorithm>
struct D3DDriver { struct ShaderConstant { int data[11]; }; };
template<> D3DDriver::ShaderConstant* __cdecl std::_Copy_backward_opt<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::forward_iterator_tag>(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// Copies shader constants backward into the destination range.
// FUNCTION: 0x00871FA0 std::_Copy_backward_opt
template D3DDriver::ShaderConstant* __cdecl std::_Copy_backward_opt(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
