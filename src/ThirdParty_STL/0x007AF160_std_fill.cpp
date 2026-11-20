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

namespace ECBase {
struct PrereqItem { int pad[4]; };
template<class T> struct ECDynArray {
    int d[4];
    ECDynArray& operator=(const ECDynArray& other);
};
}
// Fills a range of ECDynArray<PrereqItem> (16-byte elements) with copies of *value.
// FUNCTION: 0x007AF160 std::fill<ECBase::ECDynArray<ECBase::PrereqItem>*>
void* g_0_0 = (void*)(void(*)(ECBase::ECDynArray<ECBase::PrereqItem>*,ECBase::ECDynArray<ECBase::PrereqItem>*,const ECBase::ECDynArray<ECBase::PrereqItem>&))&std::fill<ECBase::ECDynArray<ECBase::PrereqItem>*,ECBase::ECDynArray<ECBase::PrereqItem> >;
