#include <vector>
namespace OnlineFeatures {
struct Achievement {
char data[292];
    ~Achievement();
    bool operator==(const Achievement&) const;
    bool operator<(const Achievement&) const;
};
}
// FUNCTION: 0x00484280 std::vector<OnlineFeatures::Achievement>::resize
template class std::vector<OnlineFeatures::Achievement>;
