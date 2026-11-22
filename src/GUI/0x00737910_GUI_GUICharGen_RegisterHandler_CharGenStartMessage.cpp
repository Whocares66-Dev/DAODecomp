#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
// Keep the header's callback-only receivers separate from the complete local layouts.
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"
#undef GUICharGenBase
#undef GUICharGen
#include "Messages/Private/MessageHandler.h"
// The legacy registry dispatch facade is a class, unlike namespace Messages.
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

namespace Messages {
struct ClassNode { int id; ClassNode* parent; };
class Message { public: static ClassNode s_classInfo; };
class GameMessage : public Message { public: static ClassNode s_classInfo; struct GetType { static unsigned s_guard; }; };
class CharGenStartMessage : public GameMessage { public: static ClassNode s_classInfo; struct GetType { static unsigned s_guard; }; };
}

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    static Messages::ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
};



class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static Messages::ClassNode s_classInfo;
    struct GetClassInfo { static unsigned s_guard; };
    void RegisterHandler_CharGenStartMessage();
    bool HandleMessage_CharGenStartMessage(const Messages::CharGenStartMessage& msg);
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    Messages::CharGenStartMessage, &GUI::GUICharGen::HandleMessage_CharGenStartMessage> CharGenHandler;
template<> inline CharGenHandler::MemberFunctionMessageHandler() {}
__forceinline CharGenHandler* ConstructHandler(CharGenHandler* h,
    bool (GUI::GUICharGen::*callback)(const Messages::CharGenStartMessage&)) {
    h->CharGenHandler::MemberFunctionMessageHandler();
    *reinterpret_cast<bool (GUI::GUICharGen::**)(const Messages::CharGenStartMessage&)>(&h->handlerFn) = callback;
    return h;
}

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737910
void GUI::GUICharGen::RegisterHandler_CharGenStartMessage()
{
    CharGenHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = ConstructHandler((CharGenHandler*)mem, &GUICharGen::HandleMessage_CharGenStartMessage);
    } else {
        h = 0;
    }
    if ((Messages::CharGenStartMessage::GetType::s_guard & 1) == 0) {
        Messages::CharGenStartMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        Messages::CharGenStartMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassNode*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned*)&GUICharGen::s_classInfo, (unsigned*)&Messages::CharGenStartMessage::s_classInfo, (unsigned)h);
}
