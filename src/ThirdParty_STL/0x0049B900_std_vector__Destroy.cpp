#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <algorithm>
#include <memory>
#include <utility>
#include <hash_map>

struct Offer { std::wstring w; int d[86];  ~Offer(); bool operator==(const Offer& o) const { return d[0] == o.d[0]; } bool operator<(const Offer& o) const { return d[0] < o.d[0]; } }; Offer::~Offer() {}
// FUNCTION: 0x0049B900 std::vector<Offer>::_Destroy
template class std::vector<Offer >;
