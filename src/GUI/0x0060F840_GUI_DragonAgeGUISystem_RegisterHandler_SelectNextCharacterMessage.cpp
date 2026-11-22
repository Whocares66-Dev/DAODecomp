#include "SelectNextCharacterMessage.h"
// The observer header carries its own class-node declaration.
#define ClassInfo ObserverClassInfo
#include "Messages/MessageObserver.h"
#undef ClassInfo
// Keep the registry's legacy STL and send facade separate.
#define std RegistryStd
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#undef std
// The handler header supplies callback lists, not receiver layouts.
#define GUISystem GUISystemCallbacks
#define DragonAgeGUISystem DragonAgeGUISystemCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef DragonAgeGUISystem
#undef GUISystem

void* operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}
extern unsigned int DAT_00C33200;
extern unsigned int DAT_00C1D264;
namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    int unk0;
};
}
class IGUISystem : public SmartData::SmartObject {
public:
    static void* StaticClassIdPtr();
};
namespace GUI {
class GUISystem : public IGUISystem {
public:
    struct ClassInfoT { int unk0; void* parent; };
    static ClassInfoT s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
};
class DragonAgeGUISystem : public GUISystem {
public:
    struct ClassInfoT { int unk0; void* parent; };
    static ClassInfoT s_classInfo;
    struct GetClassInfo { static unsigned int s_guard; };
    void RegisterHandler_SelectNextCharacterMessage();
    bool HandleMessage_SelectNextCharacterMessage(const SelectNextCharacterMessage& message);
};
}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::DragonAgeGUISystem,
    SelectNextCharacterMessage,
    &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::DragonAgeGUISystem::*Fn)(const SelectNextCharacterMessage&);
    Fn fn = &GUI::DragonAgeGUISystem::HandleMessage_SelectNextCharacterMessage;
    *(Fn*)&handlerFn = fn;
}

// FUNCTION: 0x0060F840
void GUI::DragonAgeGUISystem::RegisterHandler_SelectNextCharacterMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler;
    } else {
        h = 0;
    }
    if (!(DAT_00C33200 & 1)) {
        DAT_00C33200 |= 1;
        if (!(DAT_00C1D264 & 1)) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SelectNextCharacterMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if (!(GUI::DragonAgeGUISystem::GetClassInfo::s_guard & 1)) {
        GUI::DragonAgeGUISystem::GetClassInfo::s_guard |= 1;
        if (!(GUI::GUISystem::GetClassInfo::s_guard & 1)) {
            GUI::GUISystem::GetClassInfo::s_guard |= 1;
            GUI::GUISystem::s_classInfo.parent = IGUISystem::StaticClassIdPtr();
        }
        GUI::DragonAgeGUISystem::s_classInfo.parent = &GUI::GUISystem::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GUI::DragonAgeGUISystem::s_classInfo, (unsigned int*)&SelectNextCharacterMessage::s_classInfo, (unsigned int)h);
}
