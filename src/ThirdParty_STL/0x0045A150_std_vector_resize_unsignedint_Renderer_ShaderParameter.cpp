#include <string>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}
#include <vector>
namespace Renderer {
struct ShaderParameter { std::wstring name; int unk1C[9]; };
}
// FUNCTION: 0x0045A150 std::vector<Renderer::ShaderParameter>::resize
template class std::vector<Renderer::ShaderParameter>;
