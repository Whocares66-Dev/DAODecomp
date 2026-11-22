#include "Messages/MessageReceiver.h"
#include "Messages/Private/MessageHandler.h"
// The catalog supplies a minimal receiver interface, separate from this definition.
#define GUICharGenBase GUICharGenBaseHandlerInterface
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#include "CharGenEndMessage.h"
// The registry's legacy sender facade conflicts with the Messages namespace.
#define Messages RegistryMessages
#include "MessageRegistry.h"
#undef Messages

void* __cdecl operator_new(unsigned int size);
inline Messages::Private::MessageHandler::MessageHandler() {}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase : public GUIScene {
public:
    struct GetClassInfo { static unsigned s_guard; };
    static Messages::ClassInfo s_classInfo;
    bool HandleMessage_CharGenEndMessage(const CharGenEndMessage& message);
    void RegisterHandler_CharGenEndMessage();
};
}

__forceinline void* operator new(unsigned int, void* p) { return p; }
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGenBase, CharGenEndMessage, &GUI::GUICharGenBase::HandleMessage_CharGenEndMessage> CharGenEndHandler;
inline CharGenEndHandler* ConstructHandler(void* storage, bool (GUI::GUICharGenBase::*fn)(const CharGenEndMessage&))
{
    CharGenEndHandler* h = new (storage) CharGenEndHandler();
    *(bool (GUI::GUICharGenBase::**)(const CharGenEndMessage&))(&h->handlerFn) = fn;
    return h;
}

// FUNCTION: 0x007FD0A0
void GUI::GUICharGenBase::RegisterHandler_CharGenEndMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGenBase, CharGenEndMessage, &GUICharGenBase::HandleMessage_CharGenEndMessage> Handler;
    void* storage = operator_new(0x10);
    Handler* h;
    if (storage != 0) {
        h = ConstructHandler(storage, &GUICharGenBase::HandleMessage_CharGenEndMessage);
    } else {
        h = 0;
    }
    if ((CharGenEndMessage::GetType::s_guard & 1) == 0) {
        CharGenEndMessage::GetType::s_guard = CharGenEndMessage::GetType::s_guard | 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard = Messages::GameMessage::GetType::s_guard | 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenEndMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
        GUICharGenBase::GetClassInfo::s_guard = GUICharGenBase::GetClassInfo::s_guard | 1;
        GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
    }
    MessageRegistry* reg = (MessageRegistry*)this;
    reg->Register((unsigned int*)&GUICharGenBase::s_classInfo, (unsigned int*)&CharGenEndMessage::s_classInfo, (unsigned int)h);
}
