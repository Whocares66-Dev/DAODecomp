#include <vector>
struct Resource { int d[16]; ~Resource(); Resource& operator=(const Resource&); bool operator==(const Resource& o) const { return d[0] == o.d[0]; } bool operator<(const Resource& o) const { return d[0] < o.d[0]; } };
// FUNCTION: 0x004CD710 std::vector<Resource>::erase
template class std::vector<Resource>;
