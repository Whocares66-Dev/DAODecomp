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

namespace GUI { namespace HeadPreset { struct ModelWeight { int d[3];   bool operator==(const ModelWeight& o) const { return d[0] == o.d[0]; } bool operator<(const ModelWeight& o) const { return d[0] < o.d[0]; } };  } }
// FUNCTION: 0x00807C70 std::vector<GUI::HeadPreset::ModelWeight>::push_back
template class std::vector<GUI::HeadPreset::ModelWeight >;
