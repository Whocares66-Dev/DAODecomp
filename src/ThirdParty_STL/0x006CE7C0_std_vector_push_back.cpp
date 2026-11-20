#include <vector>
namespace SaveLoadProxy { struct SaveEntry { int data[20]; SaveEntry(); SaveEntry(const SaveEntry&); ~SaveEntry(); }; }
// FUNCTION: 0x006CE7C0 std::vector<SaveLoadProxy::SaveEntry>::push_back
template class std::vector<SaveLoadProxy::SaveEntry>;
