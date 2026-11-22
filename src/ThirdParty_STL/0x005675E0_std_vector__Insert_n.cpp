// best attempt, score 8 (0 = match), GPT-6.1 Sol (Codex): Score 8: all 470 bytes identical, only two address-library name mismatches remain. Declaring the real basic_string wchar_t destructor specialization without a body fixes both ebx/edi allocation and EH state placement; copy specialization is optional. Tried implicit/explicit copy and destruction, throw specifications, field types, assignment, alignment, member-only instantiation, and inline depths; no lawful naming repair. NAME: 0x00567260 std::_Uninit_fill_n<GraphicsStructures::ModelExport*,unsigned int,GraphicsStructures::ModelExport> cannot be right because VC8 vector header instantiation emits vector<ModelExport>::_Ufill here, a thiscall three-argument helper returning a pointer; real std::_Uninit_fill_n returns void and takes allocator/tag arguments. Already matched src/ThirdParty_STL/0x00567260_std__Uninit_fill_n.cpp itself annotates vector<ModelExport>::_Ufill. NAME: 0x00567230 std::_Destroy_range<GraphicsStructures::ModelExport*> cannot be right because the identical-byte real header instantiation calls vector<ModelExport>::_Destroy with this in ecx and two stack arguments; real std::_Destroy_range takes an allocator argument. Best candidate preserved; no names faked.
#include <vector>
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const basic_string&);
template<> basic_string<wchar_t>::~basic_string();
}
#pragma inline_depth(1)
namespace GraphicsStructures {
__declspec(align(4)) struct ModelExport {
 std::wstring name; int unk1C, unk20, unk24;
 __forceinline ModelExport(const ModelExport& o) : name(o.name), unk1C(o.unk1C), unk20(o.unk20), unk24(o.unk24) {}
 ModelExport(); ~ModelExport() {}
};
}
#pragma inline_depth(8)
// FUNCTION: 0x005675E0 std::vector<GraphicsStructures::ModelExport>::_Insert_n
template class std::vector<GraphicsStructures::ModelExport>;
