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

namespace CCModule {
struct AreaListEntry {
    std::wstring name;
    int data[4];
    AreaListEntry(const AreaListEntry& other);
    ~AreaListEntry();
};
}
// FUNCTION: 0x006036F0 std::_Uninit_copy<CCModule::AreaListEntry*,CCModule::AreaListEntry*>
void* force_0 = (void*)(CCModule::AreaListEntry*(*)(CCModule::AreaListEntry*, CCModule::AreaListEntry*, CCModule::AreaListEntry*, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag))&std::_Uninit_copy<CCModule::AreaListEntry*, CCModule::AreaListEntry*>;

