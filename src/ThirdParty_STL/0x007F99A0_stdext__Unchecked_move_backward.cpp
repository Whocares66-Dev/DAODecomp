#include <algorithm>
#include <memory>
#include <utility>
#include <string>

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[0x16];
};
}
namespace FilteredGroupedItemView {
struct Entry : SmartData::SmartObject {
    int d[34];
    bool operator==(const Entry& other) const { return d[0] == other.d[0]; }
    bool operator<(const Entry& other) const { return d[0] < other.d[0]; }
};
}
// FUNCTION: 0x007F99A0 stdext::_Unchecked_move_backward<FilteredGroupedItemView::Entry*,FilteredGroupedItemView::Entry*>
template FilteredGroupedItemView::Entry* stdext::_Unchecked_move_backward<FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*>(FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*, FilteredGroupedItemView::Entry*);
