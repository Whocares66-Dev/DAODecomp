#include <algorithm>
#include <string>
namespace D3DDriver {
struct ShaderConstant {
    std::string name;
    int unk1C;
    unsigned int unk20;
    int unk24;
    bool unk28;
    bool operator<(const ShaderConstant& rhs) const { if (unk1C == rhs.unk1C) return unk20 < rhs.unk20; return false; }
};
}
// FUNCTION: 0x0087A270 std::_Push_heap<D3DDriver::ShaderConstant*,int,D3DDriver::ShaderConstant>
template void std::_Push_heap(D3DDriver::ShaderConstant*, int, int, D3DDriver::ShaderConstant);
