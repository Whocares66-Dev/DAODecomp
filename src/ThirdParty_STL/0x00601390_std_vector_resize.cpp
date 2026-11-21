#include <vector>
namespace CCModule { struct TagIndexEntry { char d[136]; bool operator==(const TagIndexEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TagIndexEntry& o) const { return d[0] < o.d[0]; } }; }
// FUNCTION: 0x00601390 std::vector<CCModule::TagIndexEntry>::resize
template void std::vector<CCModule::TagIndexEntry>::resize(unsigned int, CCModule::TagIndexEntry);
