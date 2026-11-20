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

namespace Animation {
namespace ModelAnimationTree {
struct Entry {
    int d[13];
    ~Entry();
};
}
}

namespace std {
template<class _FwdIt> void __stdcall _Destroy_range(_FwdIt _First, _FwdIt _Last) {
    for (; _First != _Last; ++_First)
        _First->~Entry();
}
}
// FUNCTION: 0x008122B0 std::_Destroy_range<Animation::ModelAnimationTree::Entry *>
template void __stdcall std::_Destroy_range<Animation::ModelAnimationTree::Entry *>(Animation::ModelAnimationTree::Entry *, Animation::ModelAnimationTree::Entry *);
