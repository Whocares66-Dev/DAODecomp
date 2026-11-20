#define inline __forceinline
#include <algorithm>
#include <string>
#undef inline
namespace D3DDriver { struct ShaderConstant { std::string name; int unk1C, unk20, unk24; bool unk28; }; }
// FUNCTION: 0x0087A160 std::iter_swap<D3DDriver::ShaderConstant*,D3DDriver::ShaderConstant*>
template void std::iter_swap(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*);
