#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)




namespace std {
class _Tree {
public:
    _Tree(const _Tree& other);
    ~_Tree();
    int pad[3];
};
}

struct TreeBlock {
    std::_Tree tree;
    unsigned int unk80;
    unsigned int unk84;
};

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    FilteredGroupedItemView(const FilteredGroupedItemView& right);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual SmartData::SmartObject* Clone();
    virtual int RegisterClass();
    virtual ~FilteredGroupedItemView();

    unsigned int unk58;
    unsigned int unk5C;
    std::vector<int> unk60;
    unsigned int unk70;
    TreeBlock unk74;
};

// FUNCTION: 0x007FB400
FilteredGroupedItemView::FilteredGroupedItemView(const FilteredGroupedItemView& right)
    : SmartData::SmartObject(right), unk58(right.unk58), unk5C(right.unk5C), unk60(right.unk60), unk70(right.unk70), unk74(right.unk74)
{
}
