#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#include "CharGenSelectClassMessage.h"
#undef GetClassInfo
#include "Messages/Private/MessageHandler.h"
// The shared receiver declarations contain only callback overloads.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen
// Avoid the legacy sender class's collision with the message namespace.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase : public GUIScene, public GUICharGenBaseCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};
class GUICharGen : public GUICharGenBase, public IPaperdollLister, public GUICharGenCallbacks {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    void RegisterHandler_CharGenSelectClassMessage();
    bool HandleMessage_CharGenSelectClassMessage(const CharGenSelectClassMessage& msg);
};
}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    CharGenSelectClassMessage, &GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::GUICharGen::**)(const CharGenSelectClassMessage&))&handlerFn =
        &GUI::GUICharGen::HandleMessage_CharGenSelectClassMessage;
}
}}
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737B20
void GUI::GUICharGen::RegisterHandler_CharGenSelectClassMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Handler;
    } else {
        h = 0;
    }
    if ((CharGenSelectClassMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectClassMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectClassMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(reinterpret_cast<unsigned int*>(&GUICharGen::s_classInfo), reinterpret_cast<unsigned int*>(&CharGenSelectClassMessage::s_classInfo), reinterpret_cast<unsigned int>(h));
}
