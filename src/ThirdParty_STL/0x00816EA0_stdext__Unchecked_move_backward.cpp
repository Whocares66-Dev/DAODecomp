#include <vector>
#include <string>
namespace Animation { namespace AnimationTreeBuilder { struct Node { std::wstring w; int d[12]; }; } }
// FUNCTION: 0x00816EA0 stdext::_Unchecked_move_backward<Animation::AnimationTreeBuilder::Node *,Animation::AnimationTreeBuilder::Node *>
void* p = (void*)(Animation::AnimationTreeBuilder::Node*(*)(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*))&stdext::_Unchecked_move_backward<Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*>;
