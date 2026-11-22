#include <algorithm>
#include <functional>
#include <string>
namespace D3DDriver { struct ShaderConstant { std::string name; unsigned int unk1C, unk20; int unk24; bool unk28; bool operator<(const ShaderConstant& other) const { if (unk1C != other.unk1C) return false; return unk20 < other.unk20; } }; }
namespace std { template<> void iter_swap<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*>(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*); template<> void _Median<D3DDriver::ShaderConstant*, less<D3DDriver::ShaderConstant> >(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, less<D3DDriver::ShaderConstant>); }
// FUNCTION: 0x0087AA70 std::_Unguarded_partition
template std::pair<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*> std::_Unguarded_partition(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::less<D3DDriver::ShaderConstant>);
