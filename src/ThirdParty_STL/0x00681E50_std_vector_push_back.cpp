#include <vector>
class CCArea { public: struct StageEntry { StageEntry(); StageEntry(const StageEntry&); ~StageEntry(); int pad[20]; bool operator==(const StageEntry& o) const { return pad[0] == o.pad[0]; } bool operator<(const StageEntry& o) const { return pad[0] < o.pad[0]; } }; };
// FUNCTION: 0x00681E50 std::vector<CCArea::StageEntry>::push_back
template class std::vector<CCArea::StageEntry>;
