#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace GraphicsStructures {
struct ClothAttachment {
    int unk0[2];
    std::wstring unk8;
    int unk24[5];
};
}
// FUNCTION: 0x0058D470 std::vector<GraphicsStructures::ClothAttachment>::erase
template class std::vector<GraphicsStructures::ClothAttachment>;

