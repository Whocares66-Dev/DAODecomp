#include <vector>
namespace SaveLoadProxy { struct SaveEntry { int data[20]; ~SaveEntry(); }; }
// FUNCTION: 0x006CE5D0 std::vector<SaveLoadProxy::SaveEntry>::resize
template class std::vector<SaveLoadProxy::SaveEntry>;
