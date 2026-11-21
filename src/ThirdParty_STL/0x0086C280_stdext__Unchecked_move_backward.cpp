#include <vector>
#include <algorithm>
namespace InputMapper {
struct Entry {
    int d[10];
    Entry& operator=(const Entry& o) { for (int i=0; i<10; ++i) d[i]=o.d[i]; return *this; }
    bool operator==(const Entry& o) const { return d[0]==o.d[0]; }
    bool operator<(const Entry& o) const { return d[0]<o.d[0]; }
};
}
// FUNCTION: 0x0086C280 stdext::_Unchecked_move_backward<InputMapper::Entry*,InputMapper::Entry*>
InputMapper::Entry* (*g)(InputMapper::Entry*,InputMapper::Entry*,InputMapper::Entry*) = &stdext::_Unchecked_move_backward<InputMapper::Entry*,InputMapper::Entry*>;
