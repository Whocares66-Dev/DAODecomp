#include <map>
#include <string>
#include <algorithm>
template<> std::wstring& std::wstring::operator=(const std::wstring&);
class CCModule {
public:
    struct AreaListEntry {
        std::map<std::wstring, int> areas;
        std::wstring name;
        int unk28;
        AreaListEntry& operator=(const AreaListEntry& other) {
            if (this != &other) {
                areas = other.areas;
                name = other.name;
                unk28 = other.unk28;
            }
            return *this;
        }
    };
};
// FUNCTION: 0x00601C20 std::_Copy_opt<CCModule::AreaListEntry*,CCModule::AreaListEntry*>
template CCModule::AreaListEntry* std::_Copy_opt(CCModule::AreaListEntry*, CCModule::AreaListEntry*, CCModule::AreaListEntry*, std::random_access_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);
