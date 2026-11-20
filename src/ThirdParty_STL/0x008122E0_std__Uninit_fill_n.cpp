#include <vector>
namespace Animation { namespace ModelAnimationTree {
struct Entry { int d[13]; bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } };
} }
// FUNCTION: 0x008122E0 std::vector<Animation::ModelAnimationTree::Entry>::_Ufill
template class std::vector<Animation::ModelAnimationTree::Entry>;
