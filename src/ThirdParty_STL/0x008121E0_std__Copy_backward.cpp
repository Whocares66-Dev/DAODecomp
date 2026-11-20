#include <algorithm>
#include <iterator>

namespace Animation { namespace ModelAnimationTree {
class Entry {
public:
    Entry& operator=(const Entry& other);
    int data[13];
};
} }

namespace std {
struct TagC {};
template<class I, class O, class A, class B, class C> O __cdecl _Copy_backward_opt(I, I, O, A, B, C);
template<class I, class O> O __cdecl _Copy_backward(I first, I last, O volatile dest)
{
    return _Copy_backward_opt(first, last, dest, dest, dest, TagC());
}
}

// FUNCTION: 0x008121E0 std::_Copy_backward<Animation::ModelAnimationTree::Entry *,Animation::ModelAnimationTree::Entry *>
template Animation::ModelAnimationTree::Entry* std::_Copy_backward<Animation::ModelAnimationTree::Entry*, Animation::ModelAnimationTree::Entry*>(Animation::ModelAnimationTree::Entry*, Animation::ModelAnimationTree::Entry*, Animation::ModelAnimationTree::Entry*);
