#include <memory>
namespace std {
class wstring { public: wstring(); wstring(const wstring&); ~wstring(); int pad[7]; };
}
namespace SaveLoadProxy {
class SaveEntry {
public:
    SaveEntry();
    SaveEntry(const SaveEntry& src);
    ~SaveEntry();
    std::wstring first;
    int unk18, unk1C, unk20, unk24, unk28, unk2C;
    std::wstring second;
};
}
// FUNCTION: 0x006CBE70 std::_Uninit_copy<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*,std::allocator<SaveLoadProxy::SaveEntry>>
template SaveLoadProxy::SaveEntry* std::_Uninit_copy(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, std::allocator<SaveLoadProxy::SaveEntry>&, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

