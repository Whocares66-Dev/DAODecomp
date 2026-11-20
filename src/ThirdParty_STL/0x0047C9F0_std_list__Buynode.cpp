#include <list>
#include <string>
class LocString {
public:
    unsigned int resolved;
    unsigned int stringId;
    std::wstring text;
    unsigned int flags;
    bool operator==(const LocString&) const;
    bool operator<(const LocString&) const;
};
// FUNCTION: 0x0047C9F0 std::list<LocString>::_Buynode
template class std::list<LocString>;

