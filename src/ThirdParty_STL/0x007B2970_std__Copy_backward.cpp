#include <algorithm>
namespace Animation { struct AnimationTreeBuilder { struct Node { int data[19]; }; }; }
template<> Animation::AnimationTreeBuilder::Node* __cdecl std::_Copy_backward_opt<Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, std::forward_iterator_tag>(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
// Copies animation tree nodes backward into the destination range.
// FUNCTION: 0x007B2970 std::_Copy_backward_opt
template Animation::AnimationTreeBuilder::Node* __cdecl std::_Copy_backward_opt(Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, Animation::AnimationTreeBuilder::Node*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
