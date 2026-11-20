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

namespace OnlineFeatures {
struct Achievement {
    Achievement();
    Achievement(const Achievement& other) { for (int i = 0; i < 0x49; ++i) pad[i] = other.pad[i]; }
    ~Achievement();
    int pad[0x49];
};
}

// FUNCTION: 0x00485770 std::vector<OnlineFeatures::Achievement>::resize
template class std::vector<OnlineFeatures::Achievement>;
