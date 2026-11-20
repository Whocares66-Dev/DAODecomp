#pragma inline_depth(6)
#include <map>
#include <vector>

struct Key20 {
    int a, b, c, d, e;
    bool operator<(const Key20& other) const;
};
struct Value {
    std::vector<void*> items;
};

// FUNCTION: 0x00848C90 std::_Tree::_Erase
template class std::map<Key20, Value>;
