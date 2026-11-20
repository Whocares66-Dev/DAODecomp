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

namespace Animation { namespace AnimationTreeBuilder {
struct Node {
    int data[19];
    Node(const Node& other);
    ~Node();
};
}}
// FUNCTION: 0x00816ED0 std::_Uninit_fill_n<Animation::AnimationTreeBuilder::Node *,unsigned int,Animation::AnimationTreeBuilder::Node,std::allocator<Animation::AnimationTreeBuilder::Node>>
void* g_0_0 = (void*)(void(*)(Animation::AnimationTreeBuilder::Node*,unsigned int,const Animation::AnimationTreeBuilder::Node&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Animation::AnimationTreeBuilder::Node*,unsigned int,Animation::AnimationTreeBuilder::Node>;
void* g_0_1 = (void*)(void(*)(Animation::AnimationTreeBuilder::Node*,unsigned int,const Animation::AnimationTreeBuilder::Node&,std::allocator<Animation::AnimationTreeBuilder::Node>&,std::_Nonscalar_ptr_iterator_tag,std::_Range_checked_iterator_tag))&std::_Uninit_fill_n<Animation::AnimationTreeBuilder::Node*,unsigned int,Animation::AnimationTreeBuilder::Node,std::allocator<Animation::AnimationTreeBuilder::Node>>;
