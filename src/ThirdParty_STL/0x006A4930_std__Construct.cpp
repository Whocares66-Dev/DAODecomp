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

class StringHandlePair {
public:
    StringHandlePair(const StringHandlePair& source);
    std::wstring text;
    int pad0[6];
    int res;
    ~StringHandlePair();
};
// FUNCTION: 0x006A4930 std::_Construct<StringHandlePair,StringHandlePair>
void* g_0_0 = (void*)(void(*)(StringHandlePair*, const StringHandlePair&))&std::_Construct<StringHandlePair, StringHandlePair>;
