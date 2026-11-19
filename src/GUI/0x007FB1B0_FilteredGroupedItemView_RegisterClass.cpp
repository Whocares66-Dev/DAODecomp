// Candidate for 0x007FB1B0 FilteredGroupedItemView::RegisterClass.

namespace SmartData {
class SmartObject {
public:
    void RegisterClass();
};
}

class FilteredGroupedItemView : public SmartData::SmartObject {
public:
    int* StaticClassInfo();
    void RegisterClass();
};

// FUNCTION: 0x007FB1B0
void FilteredGroupedItemView::RegisterClass()
{
    if (*StaticClassInfo() == -1) {
        SmartData::SmartObject::RegisterClass();
    }
}
