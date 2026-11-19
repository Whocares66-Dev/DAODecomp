#include <new>

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    FilteredGroupedItemView(const FilteredGroupedItemView& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~FilteredGroupedItemView();

    int pad0[(0x58 - 0x04) / 4];
    unsigned int field58;
    int pad1[(0x70 - 0x5C) / 4];
    unsigned int field70;
    int pad2[(0x88 - 0x74) / 4];
};

// FUNCTION: 0x007FBB20
void* FilteredGroupedItemView::Clone()
{
    return new FilteredGroupedItemView(*this);
}
