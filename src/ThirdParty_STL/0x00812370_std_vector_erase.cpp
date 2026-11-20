#include <vector>
namespace Animation { class ModelAnimationTree { public: struct Entry { int d[13]; ~Entry(); bool operator==(const Entry& o) const { return d[0] == o.d[0]; } bool operator<(const Entry& o) const { return d[0] < o.d[0]; } }; }; }
// FUNCTION: 0x00812370 std::vector<Animation::ModelAnimationTree::Entry>::erase
template class std::vector<Animation::ModelAnimationTree::Entry>;
