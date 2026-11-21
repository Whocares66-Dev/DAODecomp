#include <algorithm>
#include <functional>
namespace D3DDriver {
struct ShaderConstant {
    int pad[7];
    unsigned int unk1C, unk20;
    int tail[2];
    bool operator<(const ShaderConstant& other) const {
        if (unk1C != other.unk1C) return false; return unk20 < other.unk20;
    }
};
}
// FUNCTION: 0x0087AC70 std::_Insertion_sort<D3DDriver::ShaderConstant*,std::less<D3DDriver::ShaderConstant>>
template void std::_Insertion_sort(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::less<D3DDriver::ShaderConstant>);

