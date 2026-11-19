#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

namespace Animation { namespace AnimationTreeBuilder { struct Node { std::wstring w; int d[12];   bool operator==(const Node& o) const { return d[0] == o.d[0]; } bool operator<(const Node& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x00816CA0 std::copy<Animation::AnimationTreeBuilder::Node*>
void* g_0_0 = (void*)(Animation::AnimationTreeBuilder::Node*(*)(Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*))&std::copy<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node* >;
void* g_0_1 = (void*)(Animation::AnimationTreeBuilder::Node*(*)(Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node*))&stdext::unchecked_copy<Animation::AnimationTreeBuilder::Node*,Animation::AnimationTreeBuilder::Node* >;
