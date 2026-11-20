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

namespace SaveLoadProxy {
struct SaveEntry {
    std::wstring first;
    int unk18, unk1C, unk20, unk24, unk28, unk2C;
    std::wstring second;
    SaveEntry& operator=(const SaveEntry&);
    ~SaveEntry();
    bool operator==(const SaveEntry&) const;
    bool operator<(const SaveEntry&) const;
};
}

// FUNCTION: 0x006CD620 stdext::_Unchecked_move_backward<SaveLoadProxy::SaveEntry*,SaveLoadProxy::SaveEntry*>
SaveLoadProxy::SaveEntry* (*g_0_0)(SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*) = &stdext::_Unchecked_move_backward<SaveLoadProxy::SaveEntry*, SaveLoadProxy::SaveEntry*>;
