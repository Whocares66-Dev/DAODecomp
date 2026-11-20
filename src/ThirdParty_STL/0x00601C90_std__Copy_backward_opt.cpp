#include <map>
#include <string>
#include <algorithm>

template<> std::wstring& std::basic_string<wchar_t>::operator=(const std::wstring&);

class CCModule {
public:
    struct AreaListEntry {
        std::map<std::wstring, int> m;
        std::wstring name;
        int value;
        AreaListEntry& operator=(const AreaListEntry& o) {
            if (this != &o) {
                m = o.m;
                name.operator=(o.name);
                value = o.value;
            }
            return *this;
        }
    };
};

// FUNCTION: 0x00601C90 std::_Copy_backward_opt<CCModule::AreaListEntry*,CCModule::AreaListEntry*>
template CCModule::AreaListEntry* std::_Copy_backward_opt(CCModule::AreaListEntry*, CCModule::AreaListEntry*, CCModule::AreaListEntry*, std::forward_iterator_tag, std::_Nonscalar_ptr_iterator_tag, std::_Range_checked_iterator_tag);

