// best attempt, score 8 (0 = match), GPT-6.1 Terra (Codex): 0 bytes differ; two reference names disagree. NAME: 0x00738BD0 std::_Uninit_fill_n<GUICharGen::SliderEntry *,unsigned int,GUICharGen::SliderEntry> cannot be right because the VC8 vector header emits std::vector<GUICharGen::SliderEntry>::_Ufill at this call; previously matched 0x00738BD0 is vector<SaveLoadProxy::SaveEntry>::_Ufill. NAME: 0x00738BA0 std::_Destroy_range<GUICharGen::SliderEntry *,std::allocator<GUICharGen::SliderEntry> > cannot be right because the VC8 vector header emits std::vector<GUICharGen::SliderEntry>::_Destroy at this call. Exact bytes match with the real VC8 vector header and 80-byte SliderEntry.
#include <vector>
#include <string>
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
namespace GUICharGen {
struct SliderEntry {
    int unk0, unk4, unk8;
    std::wstring name;
    int rest[10];
    SliderEntry();
    SliderEntry(const SliderEntry&);
    SliderEntry& operator=(const SliderEntry&);
    bool operator==(const SliderEntry&) const;
    bool operator<(const SliderEntry&) const;
};
}
// FUNCTION: 0x007391A0 std::vector<GUICharGen::SliderEntry>::_Insert_n
template class std::vector<GUICharGen::SliderEntry>;
