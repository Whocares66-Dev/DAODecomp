#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
namespace GraphicsStructures { struct ModelExport { std::wstring unk0; int unk1C[3]; }; }
// FUNCTION: 0x00567AB0 std::vector<GraphicsStructures::ModelExport>::resize
template class std::vector<GraphicsStructures::ModelExport>;
