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

// Element of 0x6C bytes: list node = next + prev + element = 0x74 bytes.
struct ListElem6C {
    int d[27];
    bool operator==(const ListElem6C& o) const { return d[0] == o.d[0]; }
    bool operator!=(const ListElem6C& o) const { return !(*this == o); }
    bool operator<(const ListElem6C& o) const { return d[0] < o.d[0]; }
};

// FUNCTION: 0x00569590 std::list<ListElem6C>::_Buynode
template class std::list<ListElem6C>;
