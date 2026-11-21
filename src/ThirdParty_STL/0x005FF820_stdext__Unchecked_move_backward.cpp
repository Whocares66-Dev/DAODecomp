#include <vector>
#include <algorithm>
#include <utility>

namespace CCModule {
struct TagIndexEntry {
    wchar_t name[66];
    int value;
    TagIndexEntry& operator=(const TagIndexEntry&);
    bool operator==(const TagIndexEntry&) const;
    bool operator<(const TagIndexEntry&) const;
};
}

// FUNCTION: 0x005FF820 stdext::_Unchecked_move_backward<CCModule::TagIndexEntry*,CCModule::TagIndexEntry*>
CCModule::TagIndexEntry* (*g_0_0)(CCModule::TagIndexEntry*, CCModule::TagIndexEntry*, CCModule::TagIndexEntry*) =
    &stdext::_Unchecked_move_backward<CCModule::TagIndexEntry*, CCModule::TagIndexEntry*>;
