// best attempt, score 4 (0 = match), GPT-6.1 Terra (Codex): Score 4, zero byte differences. NAME: 0x005695D0 GraphicsStructures::Morph::NodeInfo::NodeInfo cannot be right because real VC8 hash_map calls std::pair<const std::wstring, GraphicsStructures::Morph::NodeInfo>::pair; the matched callee source confirms this pair constructor. The lower_bound name now passes.
#include <string>
#include <hash_map>
namespace Graphics {
class IMemoryFootprint {
public:
 virtual ~IMemoryFootprint() {}
 virtual void GetMemoryFootprint(int*, int*) = 0;
};
}
namespace GraphicsStructures { namespace Morph {
class NodeInfo : public Graphics::IMemoryFootprint {
public:
 float unk4, unk8, unkC;
 int unk10, unk14, unk18;
 bool unk1C;
 int unk20;
 NodeInfo() : unk4(0), unk8(0), unkC(0), unk10(0), unk14(0), unk18(0), unk1C(true), unk20(0) {}
 virtual ~NodeInfo() {}
 virtual void GetMemoryFootprint(int*, int*);
};
}}
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
// FUNCTION: 0x0056AF20 stdext::hash_map::operator[]
template class stdext::hash_map<std::wstring, GraphicsStructures::Morph::NodeInfo>;
