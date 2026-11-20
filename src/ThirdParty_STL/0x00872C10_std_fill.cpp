// Candidate for 0x00872C10 std::fill<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter>.
#include <string>
#include <vector>
#include <algorithm>

namespace D3DDriver {

struct ShaderMember {
    std::string name;
    int a;
    int b;
};

struct ShaderParameter {
    std::string name;      // +0x00 (28 bytes)
    int unk1C;             // +0x1c
    int unk20;             // +0x20
    int unk24;             // +0x24
    int unk28;             // +0x28
    std::vector<unsigned char> data;          // +0x2c
    std::vector<ShaderMember> members;        // +0x3c
};

} // namespace D3DDriver

// FUNCTION: 0x00872C10 std::_Fill<D3DDriver::ShaderParameter *,D3DDriver::ShaderParameter>
// std::fill forwards to std::_Fill, whose loop is the function at this address.
template void std::_Fill<D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter>(
    D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, const D3DDriver::ShaderParameter&);
