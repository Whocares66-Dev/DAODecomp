#include <vector>
#include <string>
#include <algorithm>
#include <utility>
namespace CCModule {
struct AreaListEntry {
    int data[11];
    AreaListEntry& operator=(const AreaListEntry&);
    bool operator==(const AreaListEntry&) const;
    bool operator<(const AreaListEntry&) const;
};
}
// FUNCTION: 0x006036C0 stdext::_Unchecked_move_backward<CCModule::AreaListEntry*,CCModule::AreaListEntry*>
CCModule::AreaListEntry* (*g_0_0)(CCModule::AreaListEntry*, CCModule::AreaListEntry*, CCModule::AreaListEntry*) =
    &stdext::_Unchecked_move_backward<CCModule::AreaListEntry*, CCModule::AreaListEntry*>;
