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

struct TintBlock { std::wstring w; int d[40];  ~TintBlock(); bool operator==(const TintBlock& o) const { return d[0] == o.d[0]; } bool operator<(const TintBlock& o) const { return d[0] < o.d[0]; } }; TintBlock::~TintBlock() {}
// FUNCTION: 0x006AF2A0 std::vector<TintBlock>::_Destroy
template class std::vector<TintBlock >;
