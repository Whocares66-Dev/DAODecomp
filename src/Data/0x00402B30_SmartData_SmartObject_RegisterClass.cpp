#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

extern unsigned int DAT_00C1D1B4;

namespace SmartData {
class SmartObject {
public:
    struct ClassNode {
        int unk0;
        void* parent;
    };
    struct StaticClassInfo {
        static int s_guard;
    };
    static ClassNode s_classInfo;
    void* RegisterClass();
};
}


Messages::ClassInfo Messages::MessageObserver::s_classInfo;
SmartData::SmartObject::ClassNode SmartData::SmartObject::s_classInfo;
int SmartData::SmartObject::StaticClassInfo::s_guard;

// FUNCTION: 0x00402B30
void* SmartData::SmartObject::RegisterClass()
{
    if ((StaticClassInfo::s_guard & 1) == 0) {
        StaticClassInfo::s_guard = StaticClassInfo::s_guard | 1;
        if ((DAT_00C1D1B4 & 1) == 0) {
            DAT_00C1D1B4 = DAT_00C1D1B4 | 1;
            Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
    }
    if ((s_classInfo.unk0 == -1) && ((DAT_00C1D1B4 & 1) == 0)) {
        DAT_00C1D1B4 = DAT_00C1D1B4 | 1;
        Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
    }
    return &Messages::MessageReceiver::s_classInfo;
}
