#include <vector>
#include <string>
namespace Renderer {
struct ShaderParameter { std::wstring name; int unk1C[9]; ~ShaderParameter(); };
ShaderParameter::~ShaderParameter() {}
}
// FUNCTION: 0x00459DB0 std::vector<Renderer::ShaderParameter>::erase
template class std::vector<Renderer::ShaderParameter>;
