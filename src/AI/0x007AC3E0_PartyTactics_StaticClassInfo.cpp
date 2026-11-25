// Candidate for 0x007AC3E0 PartyTactics::StaticClassInfo.

#include "Messages/MessageReceiver.h"

#include "Messages/MessageObserver.h"

extern unsigned int DAT_00C1D1B4;

struct ClassInfo {
    int id;
    void* parent;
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

class PartyTactics {
public:
    static ClassInfo s_classInfo;
    static void* StaticClassInfo();
};

// FUNCTION: 0x007AC3E0
void* PartyTactics::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::StaticClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::StaticClassInfo::s_guard |= 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &s_classInfo;
}
