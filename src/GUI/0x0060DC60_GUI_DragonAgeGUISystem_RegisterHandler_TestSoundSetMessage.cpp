#include "GUI/TestSoundSetMessage.h"  // verified class header (tools/adopt.py)
// Import callback declarations separately from the registration class layout.
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
namespace GUI {
class StubBaseA { public: int unkA; };
class StubBaseB { public: int unkB; };
}

namespace Messages {

class MessageRegistry {
public:
    void Register(ClassInfo* owner, ClassInfo* message, void* handler);
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::TestSoundSetMessage, &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const GUI::TestSoundSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_TestSoundSetMessage;
}
} }

// FUNCTION: 0x0060DC60
void GUI::DragonAgeGUISystem::RegisterHandler_TestSoundSetMessage()
{
    Handler* h = new Handler;
    unsigned int bit = 1;
    if ((TestSoundSetMessage::GetType::s_guard & bit) == 0) {
        TestSoundSetMessage::GetType::s_guard = TestSoundSetMessage::GetType::s_guard | bit;
        TestSoundSetMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((DragonAgeGUISystem::GetClassInfo::s_guard & bit) == 0) {
        DragonAgeGUISystem::GetClassInfo::s_guard = DragonAgeGUISystem::GetClassInfo::s_guard | bit;
        if ((GUISystem::GetClassInfo::s_guard & bit) == 0) {
            GUISystem::GetClassInfo::s_guard = GUISystem::GetClassInfo::s_guard | bit;
            GUISystem::s_classInfo.parent = (Messages::ClassInfo*)IGUISystem::StaticClassIdPtr();
        }
        DragonAgeGUISystem::s_classInfo.parent = &GUISystem::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&DragonAgeGUISystem::s_classInfo, &TestSoundSetMessage::s_classInfo, h);
}
