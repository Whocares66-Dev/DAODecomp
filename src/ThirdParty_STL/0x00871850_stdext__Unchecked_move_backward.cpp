#include <vector>
#include <algorithm>
namespace D3DDriver { struct ShaderMember { int d[7]; ShaderMember& operator=(const ShaderMember&); }; }
namespace std { template<> D3DDriver::ShaderMember* _Copy_backward_opt<D3DDriver::ShaderMember*, D3DDriver::ShaderMember*>(D3DDriver::ShaderMember*, D3DDriver::ShaderMember*, D3DDriver::ShaderMember*, random_access_iterator_tag, _Nonscalar_ptr_iterator_tag, _Range_checked_iterator_tag); }
// FUNCTION: 0x00871850 stdext::_Unchecked_move_backward<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*>
D3DDriver::ShaderMember* (*g)(D3DDriver::ShaderMember*,D3DDriver::ShaderMember*,D3DDriver::ShaderMember*) = &stdext::_Unchecked_move_backward<D3DDriver::ShaderMember*,D3DDriver::ShaderMember*>;
