// Candidate for 0x007FB140 FilteredGroupedItemView::StaticClassInfo.

#include "Messages/MessageReceiver.h"
// The observer header supplies a distinct declaration of its receiver base.
#define MessageReceiver MessageObserverReceiver
#include "Messages/MessageObserver.h"
#undef MessageReceiver

typedef Messages::ClassInfo ClassInfo;

// Shared initialization guard used by MessageObserver::GetClassInfo.
extern unsigned int DAT_00C1D1B4;

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static unsigned int s_guard;
    };
};
}

class FilteredGroupedItemView {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x007FB140
void* FilteredGroupedItemView::StaticClassInfo()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard = SmartData::SmartObject::GetClassInfo::s_guard | 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 = DAT_00C1D1B4 | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        FilteredGroupedItemView::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &FilteredGroupedItemView::s_classInfo;
}
