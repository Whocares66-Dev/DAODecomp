#include <algorithm>
#include <functional>
namespace D3DDriver {
struct ShaderConstant {
    char pad[0x1c];
    int unk1C;
    unsigned int unk20;
    __forceinline bool operator<(const ShaderConstant& other) const {
        if (unk1C != other.unk1C) return false;
        return unk20 < other.unk20;
    }
};
}
namespace std { template<> void iter_swap<D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*>(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*); }
// FUNCTION: 0x0087A560 std::_Med3<D3DDriver::ShaderConstant*,std::less<D3DDriver::ShaderConstant> >
template void std::_Med3(D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, D3DDriver::ShaderConstant*, std::less<D3DDriver::ShaderConstant>);
