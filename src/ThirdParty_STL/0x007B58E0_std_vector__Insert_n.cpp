// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; +0x146 has a name mismatch. NAME: 0x007B5070 std::uninitialized_fill_n<GUI::HeadPreset::MaterialVector*,unsigned int,GUI::HeadPreset::MaterialVector> cannot be right because the VC8 vector::_Insert_n calls its member std::vector<GUI::HeadPreset::MaterialVector>::_Ufill there, and the existing matched file 0x007B5070 instantiates that member. Real VC8 vector and a 76-byte MaterialVector with Rec4C copy constructor and specialized _Destroy_range produce identical bytes.
#include <string>
class Rec4C {
public:
    Rec4C(const Rec4C&);
    std::wstring name, other;
    int unk38;
    float vec[4];
};
namespace GUI { class HeadPreset { public: struct MaterialVector : Rec4C {
    MaterialVector();
    MaterialVector(const MaterialVector& o) : Rec4C(o) {}
    ~MaterialVector();
}; }; }
namespace std {
template<> void _Destroy_range(GUI::HeadPreset::MaterialVector*, GUI::HeadPreset::MaterialVector*, allocator<GUI::HeadPreset::MaterialVector>&, _Nonscalar_ptr_iterator_tag);
}
#include <vector>
// FUNCTION: 0x007B58E0 std::vector<GUI::HeadPreset::MaterialVector>::_Insert_n
template class std::vector<GUI::HeadPreset::MaterialVector>;

