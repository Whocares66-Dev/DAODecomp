#include <vector>
#include <string>
namespace SaveLoadProxy { struct SaveEntry { std::wstring first; int unk18,unk1C,unk20,unk24,unk28,unk2C; std::wstring second; SaveEntry& operator=(const SaveEntry&); ~SaveEntry(); bool operator==(const SaveEntry&) const; bool operator<(const SaveEntry&) const; }; }
// FUNCTION: 0x006CDE20 std::vector<SaveLoadProxy::SaveEntry>::_Ucopy
template class std::vector<SaveLoadProxy::SaveEntry>;
