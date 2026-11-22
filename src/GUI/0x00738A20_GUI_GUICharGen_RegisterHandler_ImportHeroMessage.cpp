#include "ImportHeroMessage.h"
// The shared header provides callbacks without registration or RTTI members.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen

namespace Messages {
class MessageRegistry {
public:
    void Register(ClassInfo* a, ClassInfo* b, void* handler);
};
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};

class GUICharGen : public GUICharGenBase {
public:
    void RegisterHandler_ImportHeroMessage();
    bool HandleMessage_ImportHeroMessage(const ImportHeroMessage& msg);
    static Messages::ClassInfo s_classInfo;
    class GetClassInfo {
    public:
        static unsigned s_guard;
    };
};
}

void* operator_new(unsigned int size);

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    ImportHeroMessage, &GUI::GUICharGen::HandleMessage_ImportHeroMessage> Handler;
inline Messages::Private::MessageHandler::MessageHandler() {}
namespace Messages { namespace Private {
template<> inline Handler::MemberFunctionMessageHandler() {
    *(bool (GUI::GUICharGen::**)(const ImportHeroMessage&))&handlerFn =
        &GUI::GUICharGen::HandleMessage_ImportHeroMessage;
}
}}

// FUNCTION: 0x00738A20
void GUI::GUICharGen::RegisterHandler_ImportHeroMessage()
{
    Handler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = (Handler*)mem;
        h->Handler::MemberFunctionMessageHandler();
        h = (Handler*)mem;
    } else {
        h = 0;
    }
    if ((ImportHeroMessage::GetType::s_guard & 1) == 0) {
        ImportHeroMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        ImportHeroMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((Messages::MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &ImportHeroMessage::s_classInfo, h);
}
