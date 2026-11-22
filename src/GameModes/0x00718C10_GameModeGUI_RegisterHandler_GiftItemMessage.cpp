// Candidate for 0x00718C10 GameModeGUI::RegisterHandler_GiftItemMessage.
#include "GiftItemMessage.h"
// The registry has an unrelated legacy sender facade named Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages
#include "Messages/Private/MessageHandler.h"

// Extend the receiver overload declarations with this registration entry point.
#define HandleMessage(arg) HandleMessage(arg); __if_exists(GameMode) { __if_not_exists(GameMode::StaticClassInfo) { static void* StaticClassInfo(); } } __if_exists(GameModeGUI) { __if_not_exists(GameModeGUI::RegisterHandler_GiftItemMessage) { GameModeGUI(const GameModeGUI&); virtual void* GetClassInfo(); virtual void* Clone(); virtual ~GameModeGUI(); bool HandleMessage_GiftItemMessage(const ::GiftItemMessage&); void RegisterHandler_GiftItemMessage(); char pad0[0x84 - 4]; int field84; int field88; static Messages::ClassInfo s_classInfo; struct GetClassInfo { static int s_guard; }; } }
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef HandleMessage

inline Messages::Private::MessageHandler::MessageHandler() {}
void* operator_new(unsigned int size);

// FUNCTION: 0x00718C10
void GameModeGUI::RegisterHandler_GiftItemMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GameModeGUI, GiftItemMessage, &GameModeGUI::HandleMessage> Handler;
    Handler* p = (Handler*)operator_new(0x10);
    Handler* h;
    if (p != 0) {
        p->Handler::MemberFunctionMessageHandler();
        bool (GameModeGUI::*pm)(const GiftItemMessage&) = &GameModeGUI::HandleMessage_GiftItemMessage;
        struct MemberPointer { void* fn; int adj; } v;
        v.fn = *(void**)&pm;
        v.adj = 0;
        *reinterpret_cast<MemberPointer*>(&p->handlerFn) = v;
        h = p;
    } else {
        h = 0;
    }
    if ((GiftItemMessage::GetType::s_guard & 1) == 0) {
        GiftItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        GiftItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GameModeGUI::GetClassInfo::s_guard & 1) == 0) {
        GameModeGUI::GetClassInfo::s_guard |= 1;
        GameModeGUI::s_classInfo.parent = (Messages::ClassInfo*)GameMode::StaticClassInfo();
    }
    ((MessageRegistry*)this)->Register((unsigned int*)&GameModeGUI::s_classInfo, (unsigned int*)&GiftItemMessage::s_classInfo, (unsigned int)h);
}
