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

struct OfferTag { std::wstring w; int d[2];  ~OfferTag(); };
OfferTag::~OfferTag() {}
// FUNCTION: 0x0049B9F0 std::vector<OfferTag>::_Tidy
template class std::vector<OfferTag >;
