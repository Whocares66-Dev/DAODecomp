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

namespace Input {
struct BindingList {
    int data[4];
    bool operator==(const BindingList&) const { return true; }
    bool operator<(const BindingList&) const { return false; }
};
}

// FUNCTION: 0x008911E0 std::list<std::pair<int const ,Input::BindingList>,std::allocator<std::pair<int const ,Input::BindingList> > >::_Buynode
template class std::list<std::pair<const int, Input::BindingList> >;
