#include <memory>
#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
namespace GraphicsStructures {
class ModelNodeRecord {
public:
    ModelNodeRecord(const ModelNodeRecord&);
    int unk0, unk4;
    std::wstring name;
    int unk24;
    int vec[4];
};
class ClothAttachment : public ModelNodeRecord {};
}
// FUNCTION: 0x0058CEC0 std::_Uninit_fill_n<GraphicsStructures::ClothAttachment*>
template void std::_Uninit_fill_n(GraphicsStructures::ClothAttachment*, unsigned int, const GraphicsStructures::ClothAttachment&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

