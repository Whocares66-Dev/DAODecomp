// Candidate for 0x00522A70 GUI::GUIManager::StaticClassInfo.

#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
// The observer header embeds its own declaration of the receiver base.
#define MessageReceiver MessageObserverReceiverBase
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
typedef Messages::ClassInfo ClassInfo;

// Shared lazy-initialization guard used by MessageObserver::GetClassInfo.
extern unsigned int DAT_00C1D1B4;

namespace SmartData {
class SmartObject {
public:
    static ClassInfo s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
};
}

namespace GUI {
class GUIManager {
public:
    static void* StaticClassInfo();
    static ClassInfo s_classInfo;
};
}

// FUNCTION: 0x00522A70
void* GUI::GUIManager::StaticClassInfo()
{
    static int s_guard;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        if ((SmartData::SmartObject::GetClassInfo::s_guard & 1) == 0) {
            SmartData::SmartObject::GetClassInfo::s_guard |= 1;
            if ((DAT_00C1D1B4 & 1) == 0) {
                DAT_00C1D1B4 |= 1;
                Messages::MessageObserver::s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
            }
            SmartData::SmartObject::s_classInfo.parent = &Messages::MessageObserver::s_classInfo;
        }
        GUI::GUIManager::s_classInfo.parent = &SmartData::SmartObject::s_classInfo;
    }
    return &GUI::GUIManager::s_classInfo;
}
