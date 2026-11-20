#include <vector>
namespace Animation { namespace AnimationTreeBuilder { struct Node { std::vector<int> v; int d[16]; ~Node() {} bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } }; } }
// FUNCTION: 0x00817090 std::vector<Animation::AnimationTreeBuilder::Node>::_Destroy
template class std::vector<Animation::AnimationTreeBuilder::Node>;
