#include <vector>
class SaveLoadProxy { public: struct SaveEntry { std::vector<int> v; int d[4]; ~SaveEntry() {} bool operator==(const SaveEntry& o) const { return d[0] == o.d[0]; } bool operator<(const SaveEntry& o) const { return d[0] < o.d[0]; } }; };
// FUNCTION: 0x006CD9E0 std::vector<SaveLoadProxy::SaveEntry>::_Destroy
template class std::vector<SaveLoadProxy::SaveEntry>;
