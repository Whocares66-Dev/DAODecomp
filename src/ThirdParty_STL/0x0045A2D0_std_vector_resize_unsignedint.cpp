// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, 0 bytes differ; NAME: 0x004C2480 std::wstring::wstring cannot be declared with that symbol using the required real VC8 headers: std::wstring is a typedef of std::basic_string<wchar_t,...>, whose constructor emits std::basic_string<>::basic_string. Explicit constructor specialization reproduces all 71 bytes; ECBase::ECString also produces the bytes but fails the same name check.
#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(const wchar_t*);
}
namespace Renderer {
class ShaderParameter {
public:
    std::wstring name;
    int unk1C, unk20, unk24, unk28, unk2C, unk30, unk34, unk38, unk3C;
    ShaderParameter(const ShaderParameter&);
    ShaderParameter() : name(L""), unk1C(0), unk20(0), unk24(0), unk28(0), unk2C(0), unk30(0), unk3C(-1) {}
};
}
// FUNCTION: 0x0045A2D0 std::vector<Renderer::ShaderParameter>::resize
template void std::vector<Renderer::ShaderParameter>::resize(unsigned int);
