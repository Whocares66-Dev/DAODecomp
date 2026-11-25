// Candidate for 0x007EB340 Store::StaticClassInfo.

#include "Messages/MessageReceiver.h"
#include <vector>
#include "Messages/MessageObserver.h"

typedef Messages::ClassInfo ClassInfo;

// The guard belongs to the original GetClassInfo function's local static.
extern unsigned int DAT_00C1D1B4;

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct StaticClassInfo {
        static unsigned int s_guard;
    };
};
}

class Store {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};

// FUNCTION: 0x007EB340
void* Store::StaticClassInfo()
{
    static unsigned int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        if ((SmartData::SmartObject::StaticClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::StaticClassInfo::s_guard = SmartData::SmartObject::StaticClassInfo::s_guard | 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 = DAT_00C1D1B4 | 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        Store::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &Store::s_classInfo;
}
