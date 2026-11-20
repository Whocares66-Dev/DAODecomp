#include <vector>
struct OnlineRec24 { int d[9]; OnlineRec24(); OnlineRec24(const OnlineRec24&); ~OnlineRec24(); bool operator==(const OnlineRec24& o) const { return d[0] == o.d[0]; } bool operator<(const OnlineRec24& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x004909A0 std::vector<OnlineRec24>::push_back
template class std::vector<OnlineRec24>;
