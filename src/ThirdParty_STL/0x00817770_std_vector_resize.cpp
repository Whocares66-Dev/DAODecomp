#include <string>
namespace std { template<> basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> >::~basic_string(); }
#include <utility>
#include <vector>
namespace Animation { namespace AnimationTreeBuilder { struct Node { std::pair<std::wstring,std::wstring> names; int d[5]; ~Node(); bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } }; } }
#pragma inline_depth(0)
inline Animation::AnimationTreeBuilder::Node::~Node() {}
#pragma inline_depth(8)
// FUNCTION: 0x00817770 std::vector<Animation::AnimationTreeBuilder::Node>::resize
template class std::vector<Animation::AnimationTreeBuilder::Node>;
