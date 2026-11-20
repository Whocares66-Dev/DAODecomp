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

class Stub {
public:
    void ClearByte_0x0();
};

// A 64-byte member whose default constructor is one folded call on itself.
struct Sub40 {
    Sub40() { ((Stub*)this)->ClearByte_0x0(); }
    int pad[16];
};

struct OnlineRec84 { Sub40 a; Sub40 b; int c; };
// FUNCTION: 0x00484970 std::vector<OnlineRec84>::resize
template class std::vector<OnlineRec84 >;
