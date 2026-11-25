#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "Messages/Observer.h"  // verified class header
#include "Messages/Private/MessageHandler.h"
#include "GUI/ShowJournalGUIMessage.h"
#include "MessageRegistry.h"
// The shared template lists receiver overloads without their layouts.
#define DragonAgeGUISystem DragonAgeGUISystemHandlerDeclarations
#define GUISystem GUISystemHandlerDeclarations
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUISystem
#undef DragonAgeGUISystem

namespace GUI {
#include "IGUISystem.h"
class GUISystem {
public:
    static Messages::ClassInfo s_classInfo;
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        return &s_classInfo;
    }
};
class DragonAgeGUISystem : public GUISystem, public Messages::Observer {
public:
    static Messages::ClassInfo s_classInfo;
    char pad0[0x10];
    bool HandleMessage(const ShowJournalGUIMessage& message);
    void RegisterHandler_ShowJournalGUIMessage();
    __forceinline static Messages::ClassInfo* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUISystem::GetClassInfo();
            s_classInfo.parent = &GUISystem::s_classInfo;
        }
        return &s_classInfo;
    }
};
}

__forceinline void* GUI::ShowJournalGUIMessage::GetType() {
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    return &s_classInfo;
}
inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    GUI::ShowJournalGUIMessage, &GUI::DragonAgeGUISystem::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::DragonAgeGUISystem::**)(const GUI::ShowJournalGUIMessage&))&handlerFn = &GUI::DragonAgeGUISystem::HandleMessage;
}

// FUNCTION: 0x0060CFA0
void GUI::DragonAgeGUISystem::RegisterHandler_ShowJournalGUIMessage() {
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(GetClassInfo()),
        reinterpret_cast<unsigned int*>(((GUI::ShowJournalGUIMessage*)0)->GUI::ShowJournalGUIMessage::GetType()),
        reinterpret_cast<unsigned int>(new Handler));
}

