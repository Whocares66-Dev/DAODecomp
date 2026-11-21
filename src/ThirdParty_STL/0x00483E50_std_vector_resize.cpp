#include <vector>
namespace Online { class EntitlementInfo { public: int data[16]; ~EntitlementInfo(); }; }
struct PrereqItem { Online::EntitlementInfo info; bool operator==(const PrereqItem&) const; bool operator<(const PrereqItem&) const; };
// FUNCTION: 0x00483E50 std::vector<PrereqItem>::resize
template class std::vector<PrereqItem>;
