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

namespace Input { struct Binding { int d[3];   bool operator==(const Binding& o) const { return d[0] == o.d[0]; } bool operator<(const Binding& o) const { return d[0] < o.d[0]; } };  }
// FUNCTION: 0x00891840 std::vector<Input::Binding>::push_back
template class std::vector<Input::Binding >;
