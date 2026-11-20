namespace std { struct wstring { int pad[7]; wstring& operator=(const wstring&); }; }
namespace Animation { class AnimationTreeBuilder { public: struct Node { std::wstring a; std::wstring b; float f; int x,y,z,w; }; }; }
#include <algorithm>
// FUNCTION: 0x00816B40 std::_Copy_backward_opt<Animation::AnimationTreeBuilder::Node *,Animation::AnimationTreeBuilder::Node *>
template Animation::AnimationTreeBuilder::Node* std::_Copy_backward_opt(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
