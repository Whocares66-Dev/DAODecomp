// Candidate for 0x00602E30 std::fill<CCModule::AreaListEntry*,CCModule::AreaListEntry>. Check: python tools/daocheck.py <this file>
// A standard-library function: see AGENTS.md, "Standard-library functions". Include the real
// header, declare the element type, instantiate, and keep the name after the address below.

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

// The game's std::wstring::operator= is an out-of-line call here (0x004C2AB0), not expanded.
template<> std::wstring& std::wstring::operator=(const std::wstring&);

namespace CCModule {
class AreaListEntry : public std::map<int, std::wstring> {
public:
    std::wstring name;
    int unk28;
    __forceinline AreaListEntry& operator=(const AreaListEntry& o) {
        if (this != &o) {
            std::map<int, std::wstring>::operator=(o);
            name = o.name;
            unk28 = o.unk28;
        }
        return *this;
    }
};
}

namespace std {
// Explicit specialization: the library's std::fill<AreaListEntry*,AreaListEntry> body is the loop itself, not a jump to _Fill.
template<> void fill<CCModule::AreaListEntry*, CCModule::AreaListEntry>(CCModule::AreaListEntry* first, CCModule::AreaListEntry* last, const CCModule::AreaListEntry& value) {
    for (; first != last; ++first)
        *first = value;
}
}
// FUNCTION: 0x00602E30 std::fill<CCModule::AreaListEntry*,CCModule::AreaListEntry>
