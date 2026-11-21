// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero bytes differ; force-inlined KeyRecord copy with bool fields reproduced all instructions. NAME: 0x004C2510 std::wstring::wstring(const std::wstring&) cannot be declared as a distinct class constructor because the required VC8 string header defines std::wstring as a typedef of std::basic_string<wchar_t>; compiler emits std::basic_string constructor and checker rejects the equivalent name.
#pragma inline_depth(1)
#pragma auto_inline(on)
#include <map>
#include <string>
namespace InputMapper {
struct KeyRecord {
    unsigned char unk00;
    int unk04;
    std::wstring unk08;
    bool unk24, unk25, unk26;
    KeyRecord() {}
    __forceinline KeyRecord(const KeyRecord& other) : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk24(other.unk24), unk25(other.unk25), unk26(other.unk26) {}
};
}
// FUNCTION: 0x00880D60 std::_Tree_nod<std::_Tmap_traits<int,InputMapper::KeyRecord,std::less<int>,std::allocator<std::pair<int const,InputMapper::KeyRecord>>,0>>::_Node::_Node
template class std::map<int, InputMapper::KeyRecord>;

