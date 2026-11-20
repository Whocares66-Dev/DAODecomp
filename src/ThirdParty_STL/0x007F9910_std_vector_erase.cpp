#include <vector>
namespace FilteredGroupedItemView {
struct Entry {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual ~Entry();
    int data[33];
    Entry& operator=(const Entry&);
};
}
// FUNCTION: 0x007F9910 std::vector<FilteredGroupedItemView::Entry>::erase
template class std::vector<FilteredGroupedItemView::Entry>;
