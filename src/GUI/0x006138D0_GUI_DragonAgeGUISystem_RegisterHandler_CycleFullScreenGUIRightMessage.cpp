#include "SmartData/SmartObject.h"
#include "ECBase/ECString.h"
#include <vector>
#include <string>
#include <list>
#include "CycleFullScreenGUIRightMessage.h"

// The observer headers describe the same base with different container declarations.
#define ClassInfo ReceiverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
#include "Messages/Observer.h"

#include "MessageRegistry.h"

#include "Messages/Private/MessageHandler.h"
#include "GUI/DragonAgeGUISystem.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

#include "IGUISystem.h"

#include "GUI/GUISystem.h"

typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    CycleFullScreenGUIRightMessage, &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Callback)(const CycleFullScreenGUIRightMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::DragonAgeGUISystem::HandleMessage_CycleFullScreenGUIRightMessage;
}

extern unsigned DAT_00c331e8;
extern unsigned DAT_00c1d264;

// FUNCTION: 0x006138D0
void GUI::DragonAgeGUISystem::RegisterHandler_CycleFullScreenGUIRightMessage()
{
    Handler* h = new Handler;
    if ((DAT_00c331e8 & 1) == 0) {
        DAT_00c331e8 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CycleFullScreenGUIRightMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        (unsigned int*)StaticClassInfo(),
        reinterpret_cast<unsigned int*>(&CycleFullScreenGUIRightMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
