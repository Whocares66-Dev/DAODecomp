#include <new>

// Keep the registry's global facade distinct from the message namespace.
#define Messages RegistryMessagesFacade
#include "MessageRegistry.h"
#undef Messages

// Metadata declarations omitted from the message header; these add no object fields.
#define Read_UInt(arg) Read_UInt(arg); struct ClassInfo { int unk0; void* parent; }; static ClassInfo s_classInfo; class GetType { public: static int s_guard; }
#include "InstallContentMessage.h"
#undef Read_UInt

#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); bool HandleMessage_InstallContentMessage(const ::InstallContentMessage&); static void* StaticClassInfo(); void RegisterHandler_InstallContentMessage(); __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#define PRCGUIShared PRCGUIShared; __pragma(pop_macro("HandleMessage")) class PRCGUIShared
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef PRCGUIShared
#include "Messages/Private/MessageHandler.h"

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<PRCGUIShared, InstallContentMessage, &PRCGUIShared::HandleMessage> InstallHandler;
typedef bool (PRCGUIShared::*InstallMethod)(const InstallContentMessage&);

template<>
inline InstallHandler::MemberFunctionMessageHandler()
{
    InstallMethod fn = &PRCGUIShared::HandleMessage_InstallContentMessage;
    *reinterpret_cast<InstallMethod*>(&handlerFn) = fn;
}

// FUNCTION: 0x004B3D10
void PRCGUIShared::RegisterHandler_InstallContentMessage()
{
    InstallHandler* h = new InstallHandler;
    if ((InstallContentMessage::GetType::s_guard & 1) == 0) {
        InstallContentMessage::GetType::s_guard = InstallContentMessage::GetType::s_guard | 1;
        InstallContentMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)StaticClassInfo(), (unsigned int*)&InstallContentMessage::s_classInfo, (unsigned int)h);
}
