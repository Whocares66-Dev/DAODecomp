// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 504 main-function bytes match, zero byte differences, only two incorrect address-library callee names remain at +0x172 and +0x1CA. Specialized declaration of real std::basic_string<wchar_t> destructor plus inline_depth(6) and forceinline AddInEntry copy achieves exact bytes. Tested depths 0-10/255, explicit member instantiation, implicit/inline/forceinline copy, field types, destructor/assignment variants; lower depths alter helpers/frame, implicit or plain-inline copy scores 402, specialization of destructor removes register/frame differences. NAME: 0x005F1A30 std::uninitialized_fill_n<?*,unsigned int,?> cannot be right because exact VC8 vector header emits member std::vector<AddInsManager::AddInEntry>::_Ufill with ecx allocator this and ret 12; already matched source 0x005F1A30_std_uninitialized_fill_n.cpp annotates vector::_Ufill. NAME: 0x005F19B0 std::_Destroy_range<?*> cannot be right because byte-identical real VC8 vector instantiation calls member vector::_Destroy with ecx this and two stack arguments; actual free header _Destroy_range also needs allocator/tag stack arguments. No names faked.
#include <vector>
#include <string>
template<> std::basic_string<wchar_t>::~basic_string();
#pragma inline_depth(1)
class AddInsManager {
public:
    struct AddInEntry {
        std::wstring name;
        int unk1C, unk20, unk24;
        bool unk28, unk29, unk2A, unk2B;
        AddInEntry() {}
        __forceinline AddInEntry(const AddInEntry& o) : name(o.name), unk1C(o.unk1C), unk20(o.unk20), unk24(o.unk24), unk28(o.unk28), unk29(o.unk29), unk2A(o.unk2A), unk2B(o.unk2B) {}
        bool operator==(const AddInEntry& o) const { return name == o.name; }
        bool operator<(const AddInEntry& o) const { return name < o.name; }
    };
};
#pragma inline_depth(6)
// FUNCTION: 0x005F21E0 std::vector<AddInsManager::AddInEntry>::_Insert_n
template class std::vector<AddInsManager::AddInEntry>;




