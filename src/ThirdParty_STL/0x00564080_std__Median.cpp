#include <algorithm>
#include <utility>
struct PairFirstLess {
    bool operator()(const std::pair<unsigned int, unsigned int>& a,
                    const std::pair<unsigned int, unsigned int>& b) const {
        return a.first < b.first;
    }
};
// FUNCTION: 0x00564080 std::_Median<std::pair<unsigned int,unsigned int>*>
template void std::_Median<std::pair<unsigned int, unsigned int>*, PairFirstLess>(std::pair<unsigned int, unsigned int>*, std::pair<unsigned int, unsigned int>*, std::pair<unsigned int, unsigned int>*, PairFirstLess);
