#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string();
}
namespace GraphicsStructures {
struct ClothAttachment {
    int unk0[2];
    std::wstring name;
    int unk24[5];
};
}
// FUNCTION: 0x0058D420 std::vector<GraphicsStructures::ClothAttachment>::_Tidy
template class std::vector<GraphicsStructures::ClothAttachment>;
