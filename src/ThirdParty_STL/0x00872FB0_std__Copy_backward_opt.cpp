#include <algorithm>
struct D3DDriver { struct ShaderParameter { int data[19]; }; };
template<> D3DDriver::ShaderParameter* __cdecl std::_Copy_backward_opt<D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::forward_iterator_tag>(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// Copies shader parameters backward into the destination range.
// FUNCTION: 0x00872FB0 std::_Copy_backward_opt
template D3DDriver::ShaderParameter* __cdecl std::_Copy_backward_opt(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
