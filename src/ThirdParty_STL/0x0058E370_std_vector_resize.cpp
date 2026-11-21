#include <vector>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::basic_string(); }
namespace GraphicsStructures { struct ModelExport { std::wstring name; int pad[3]; }; }
// FUNCTION: 0x0058E370 std::vector<GraphicsStructures::ModelExport>::resize
template class std::vector<GraphicsStructures::ModelExport>;
