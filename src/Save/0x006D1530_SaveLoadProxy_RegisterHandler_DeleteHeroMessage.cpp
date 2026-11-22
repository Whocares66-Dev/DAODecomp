#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "DeleteHeroMessage.h"  // verified class header (tools/adopt.py)

class SaveLoadProxyBase {
public:
    virtual ~SaveLoadProxyBase() {}
    int unk4;
};

// Extend the receiver declaration supplied by the verified handler header.
#pragma push_macro("HandleMessage")
#define HandleMessage(args) HandleMessage(args); \
    bool HandleMessage_DeleteHeroMessage(args); \
    static void* StaticClassInfo(); \
    void RegisterHandler_DeleteHeroMessage(); \
    __pragma(pop_macro("HandleMessage"))
#pragma push_macro("HandleMessage")
#undef HandleMessage
#pragma push_macro("SaveLoadProxy")
#define SaveLoadProxy SaveLoadProxy; __pragma(pop_macro("SaveLoadProxy")) __pragma(pop_macro("HandleMessage")) class SaveLoadProxy : public SaveLoadProxyBase, public Messages::Observer
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)

namespace Messages {
class MessageRegistry {
public:
    void Register(void* info, ClassInfo* classInfo, void* handler);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<SaveLoadProxy, DeleteHeroMessage, &SaveLoadProxy::HandleMessage> DeleteHeroHandler;
typedef bool (SaveLoadProxy::*DeleteHeroMethod)(const DeleteHeroMessage&);
template<>
inline DeleteHeroHandler::MemberFunctionMessageHandler()
{
    DeleteHeroMethod fn = &SaveLoadProxy::HandleMessage_DeleteHeroMessage;
    *reinterpret_cast<DeleteHeroMethod*>(&handlerFn) = fn;
}

// FUNCTION: 0x006D1530
void SaveLoadProxy::RegisterHandler_DeleteHeroMessage()
{
    DeleteHeroHandler* h = new DeleteHeroHandler();
    if ((DeleteHeroMessage::GetType::s_guard & 1) == 0) {
        DeleteHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DeleteHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(SaveLoadProxy::StaticClassInfo(), &DeleteHeroMessage::s_classInfo, h);
}

