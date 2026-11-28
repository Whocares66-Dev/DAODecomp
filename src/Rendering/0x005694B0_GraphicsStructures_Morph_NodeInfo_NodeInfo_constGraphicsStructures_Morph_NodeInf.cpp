// best attempt, score 4 (0 = match), Claude Opus 5.5: 0 bytes differ (score 4,
// only names left). The function is the copy ctor of std::pair<const
// std::wstring, GraphicsStructures::Morph::NodeInfo>, a map value type, written
// as pair(const pair& r) : first(r.first), second(r.second) {}, where NodeInfo
// : IMemoryFootprint is copied by its implicit copy ctor. NAME: 0x005694B0
// GraphicsStructures::Morph::NodeInfo::NodeInfo_copy cannot be right because
// the wstring is copied at +0 and NodeInfo's vptr is stored at +0x1c, so `this`
// is a pair<const wstring, NodeInfo>, not a NodeInfo; it should be
// std::pair<std::wstring const,GraphicsStructures::Morph::NodeInfo>::pair.
// NAME: 0x004C2510 std::wstring::wstring_copy cannot be right because it is
// called as the wstring copy constructor (ecx = this, one const wstring&
// argument), so it should be std::wstring::wstring (copy ctor).
#include "Graphics/IMemoryFootprint.h" // verified class header (tools/adopt.py)
namespace std
{
class wstring
{
  public:
    wstring(const wstring &source);
    ~wstring();
    int pad0[7];
};
template <class A, class B> struct pair
{
    A first;
    B second;
    pair(const pair &r);
};
} // namespace std

namespace Graphics
{
}

namespace GraphicsStructures
{
namespace Morph
{
class NodeInfo : public Graphics::IMemoryFootprint
{
  public:
    virtual ~NodeInfo();
    virtual void GetMemoryFootprint(int *a, int *b);
    float unk4;
    float unk8;
    float unkC;
    int unk10;
    int unk14;
    int unk18;
    bool unk1C;
    int unk20;
};
} // namespace Morph
} // namespace GraphicsStructures

// FUNCTION: 0x005694B0
template <>
std::pair<const std::wstring, GraphicsStructures::Morph::NodeInfo>::pair(const pair &r)
    : first(r.first), second(r.second)
{
}
