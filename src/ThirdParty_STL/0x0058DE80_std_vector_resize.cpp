#include <vector>
#include <string>
template<> std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> >::~basic_string();
namespace GraphicsStructures {
struct ClothAttachment {
    int unk0[2];
    std::wstring name;
    int unk24[5];
};
}
// FUNCTION: 0x0058DE80 std::vector<GraphicsStructures::ClothAttachment>::resize
template class std::vector<GraphicsStructures::ClothAttachment>;

