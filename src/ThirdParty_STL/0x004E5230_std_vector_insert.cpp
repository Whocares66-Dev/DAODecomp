#include <vector>
class CTlkTable { public: struct TlkEntry { int d[3]; bool operator==(const TlkEntry& o) const { return d[0] == o.d[0]; } bool operator<(const TlkEntry& o) const { return d[0] < o.d[0]; } }; };
// FUNCTION: 0x004E5230 std::vector<CTlkTable::TlkEntry>::insert
template class std::vector<CTlkTable::TlkEntry>;
