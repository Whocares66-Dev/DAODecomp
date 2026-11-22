#include "StoreChangedMessage.h"
#include "Messages/Private/MessageHandler.h"

// The registry also declares a legacy Send facade with the namespace's name.
#define Messages LegacyMessageSender
#include "MessageRegistry.h"
#undef Messages

namespace GUI {
class GUIScene {
public:
    static Messages::ClassInfo* GetClassInfo();
};
}

// Supplement the receiver-only declaration with the store's registration members.
#pragma push_macro("public")
#define public public: \
    static Messages::ClassInfo s_classInfo; \
    struct GetClassInfo { static unsigned s_guard; }; \
    bool HandleMessage_StoreChangedMessage(const ::StoreChangedMessage&); \
    void RegisterHandler_StoreChangedMessage(); \
public __pragma(pop_macro("public"))
#pragma push_macro("public")
#undef public
#define GUIStore GUIStore; __pragma(pop_macro("public")) class GUIStore : GUIScene
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef public
#undef GUIStore

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* where) { return where; }

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUIStore, StoreChangedMessage,
    &GUI::GUIStore::HandleMessage> StoreChangedHandler;

inline Messages::Private::MessageHandler::MessageHandler() {}

template<>
inline StoreChangedHandler::MemberFunctionMessageHandler()
{
    typedef bool (GUI::GUIStore::*Handler)(const StoreChangedMessage&);
    reinterpret_cast<Handler&>(handlerFn) = &GUI::GUIStore::HandleMessage_StoreChangedMessage;
}

// FUNCTION: 0x00729BC0
void GUI::GUIStore::RegisterHandler_StoreChangedMessage()
{
    StoreChangedHandler* h;
    void* p = operator_new(0x10);
    if (p != 0) {
        h = new (p) StoreChangedHandler();
    } else {
        h = 0;
    }
    if ((StoreChangedMessage::GetType::s_guard & 1) == 0) {
        StoreChangedMessage::GetType::s_guard |= 1;
        StoreChangedMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    if ((GetClassInfo::s_guard & 1) == 0) {
        GetClassInfo::s_guard |= 1;
        s_classInfo.parent = GUIScene::GetClassInfo();
    }
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&StoreChangedMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
