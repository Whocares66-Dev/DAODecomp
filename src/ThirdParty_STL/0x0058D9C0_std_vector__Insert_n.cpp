// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): NAME: 0x0058D280 std::_Uninit_fill_n cannot be right because the VC8 vector header emits vector<ClothAttachment>::_Ufill at this exact call; matched src/ThirdParty_STL/0x0058D280_std__Uninit_fill_n.cpp identifies _Ufill. NAME: 0x0058D2C0 std::_Destroy_range cannot be right because the VC8 vector header emits vector<ClothAttachment>::_Destroy at this exact call. Candidate matches all 493 bytes; only these two reference names differ.
#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
namespace GraphicsStructures {
struct ModelNodeRecord {
    int unk0, unk4;
    std::wstring name;
    int unk24, unk28[4];
    ModelNodeRecord();
    ModelNodeRecord(const ModelNodeRecord&);
};
struct ClothAttachment : ModelNodeRecord {
    bool operator==(const ClothAttachment&) const;
    bool operator<(const ClothAttachment&) const;
};
}
// FUNCTION: 0x0058D9C0 std::vector<GraphicsStructures::ClothAttachment>::_Insert_n
template class std::vector<GraphicsStructures::ClothAttachment>;
