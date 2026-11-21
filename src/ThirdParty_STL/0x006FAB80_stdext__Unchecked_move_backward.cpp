#include <vector>
#include <string>
#include <algorithm>
#include <utility>

class CSAreaList {
public:
    struct Entry {
        int unk0[18];
        Entry& operator=(const Entry&);
        bool operator==(const Entry&) const;
        bool operator<(const Entry&) const;
    };
};

// FUNCTION: 0x006FAB80 stdext::_Unchecked_move_backward<CSAreaList::Entry*,CSAreaList::Entry*>
CSAreaList::Entry* (*g_0_0)(CSAreaList::Entry*, CSAreaList::Entry*, CSAreaList::Entry*) =
    &stdext::_Unchecked_move_backward<CSAreaList::Entry*, CSAreaList::Entry*>;
