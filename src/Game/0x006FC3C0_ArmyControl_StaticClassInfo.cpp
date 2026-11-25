#include <vector>

// The class-info initialization guards are linker-visible metadata, not
// object fields. Supply their nested declaration without changing layout.
#define s_classInfo s_classInfo; struct StaticClassInfo { static int s_guard; }
#include "Messages/MessageObserver.h"
#undef s_classInfo
// This legacy header declares a different MessageReceiver interface.
namespace LegacyMessageReceiver {
#include "Messages/MessageReceiver.h"
}

struct ClassInfo {
    int id;
    ClassInfo* parent;
};

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct StaticClassInfo {
        static int s_guard;
    };
};
}

class ArmyControl {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x006FC3C0
void* ArmyControl::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::StaticClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::StaticClassInfo::s_guard |= 1;
            if ((Messages::MessageObserver::StaticClassInfo::s_guard & 1) == 0) {
                Messages::MessageObserver::StaticClassInfo::s_guard |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = reinterpret_cast<ClassInfo*>(&Messages::MessageObserver::s_classInfo);
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
