#include <memory>
class D3DDriver { public: struct ShaderConstant { int data[11]; ShaderConstant(const ShaderConstant&); ~ShaderConstant(); }; };
namespace std {
template<> void _Construct<D3DDriver::ShaderConstant, D3DDriver::ShaderConstant>(D3DDriver::ShaderConstant*, const D3DDriver::ShaderConstant&);
template<> void allocator<D3DDriver::ShaderConstant>::destroy(D3DDriver::ShaderConstant*);
}
// Copies a shader constant into successive uninitialized elements.
// FUNCTION: 0x00871F10 std::_Uninit_fill_n
template void stdext::unchecked_uninitialized_fill_n(D3DDriver::ShaderConstant*, unsigned int, const D3DDriver::ShaderConstant&, std::allocator<D3DDriver::ShaderConstant>&);
