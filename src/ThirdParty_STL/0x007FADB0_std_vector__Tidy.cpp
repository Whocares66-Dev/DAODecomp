#include <vector>
namespace FilteredGroupedItemView {
struct Entry {
    Entry();
    virtual ~Entry();
    int data[33];
    Entry& operator=(const Entry&);
};
}
namespace ECBase { template<class T> class ECDynArray { public: void Clear(bool release); }; }
// FUNCTION: 0x007FADB0
void ECBase::ECDynArray<FilteredGroupedItemView::Entry>::Clear(bool release)
{
    std::vector<FilteredGroupedItemView::Entry>& v = *(std::vector<FilteredGroupedItemView::Entry>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<FilteredGroupedItemView::Entry> tmp;
        tmp.swap(v);
    } else if (!v.empty()) {
        v.resize(0);
    }
}
