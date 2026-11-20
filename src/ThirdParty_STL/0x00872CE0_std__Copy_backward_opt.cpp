// Candidate for 0x00872CE0 std::_Copy_backward_opt<D3DDriver::ShaderParameter*,D3DDriver::ShaderParameter*,std::_Nonscalar_ptr_iterator_tag>.
#include <string>
#include <vector>
#include <algorithm>

namespace D3DDriver {
struct ShaderMember { int unk0, unk4, unk8, unkC; };
struct ShaderParameter {
    std::string name;                    // +0x00, 0x1c bytes
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    std::vector<unsigned char> bytes;    // +0x2c
    std::vector<ShaderMember> members;   // +0x3c
};
}

// FUNCTION: 0x00872CE0 std::_Copy_backward_opt
template D3DDriver::ShaderParameter* std::_Copy_backward_opt(D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, D3DDriver::ShaderParameter*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
