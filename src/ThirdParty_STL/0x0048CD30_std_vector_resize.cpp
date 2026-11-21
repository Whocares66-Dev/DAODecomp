#include <vector>
namespace Online {
struct DatedRecord {
    char data[148];
    ~DatedRecord();
    bool operator==(const DatedRecord&) const;
    bool operator<(const DatedRecord&) const;
};
}
// FUNCTION: 0x0048CD30 std::vector<Online::DatedRecord>::resize
template class std::vector<Online::DatedRecord>;
