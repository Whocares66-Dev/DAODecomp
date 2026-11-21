#include <vector>
struct OnlineRec84 { int d[33]; OnlineRec84(const OnlineRec84&); OnlineRec84(); bool operator==(const OnlineRec84& o) const { return d[0]==o.d[0]; } bool operator<(const OnlineRec84& o) const { return d[0]<o.d[0]; } };
// FUNCTION: 0x004840E0 std::vector<OnlineRec84>::resize
template class std::vector<OnlineRec84>;



