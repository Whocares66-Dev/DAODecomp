// Candidate for 0x00737E90 GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage.

#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
#define GUICharGen GUICharGenCallbacks
#define GUICharGenBase GUICharGenBaseCallbacks
#include "Messages/Private/MemberFunctionMessageHandler.h"  // verified class header (tools/adopt.py)
#undef GUICharGenBase
#undef GUICharGen
#include "Messages/Private/MessageHandler.h"  // verified class header (tools/adopt.py)
#define Messages RegistryMessageSender
#include "MessageRegistry.h"
#undef Messages

void* operator_new(unsigned int size);

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

class GUIScene {
public:
    static void* GetClassInfo();
};
}

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};

class Message {
public:
    static MessageClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Message::s_classInfo;
        }
        return &s_classInfo;
    }
};

class CharGenUpdateBeardMessage : public GameMessage {
public:
    static MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GameMessage::GetType();
        }
        return &s_classInfo;
    }
};

}

namespace GUI {

class GUICharGenBase : public GUIScene {
public:
    static ClassNode s_classInfo;
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = GUIScene::GetClassInfo();
        }
        return &s_classInfo;
    }
};



class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static ClassNode s_classInfo;
    bool HandleMessage_CharGenUpdateBeardMessage(const Messages::CharGenUpdateBeardMessage& msg);
    void RegisterHandler_CharGenUpdateBeardMessage();
    __forceinline static void* GetClassInfo() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            GUICharGenBase::GetClassInfo();
            s_classInfo.parent = &GUICharGenBase::s_classInfo;
        }
        return &s_classInfo;
    }
};

}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<GUI::GUICharGen,
    Messages::CharGenUpdateBeardMessage, &GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage> Handler;

template<> inline Handler::MemberFunctionMessageHandler() {
    typedef bool (GUI::GUICharGen::*Callback)(const Messages::CharGenUpdateBeardMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &GUI::GUICharGen::HandleMessage_CharGenUpdateBeardMessage;
}

// FUNCTION: 0x00737E90
void GUI::GUICharGen::RegisterHandler_CharGenUpdateBeardMessage()
{
    Handler* h = new Handler;
    Messages::CharGenUpdateBeardMessage::GetType();
    GetClassInfo();
    reinterpret_cast<MessageRegistry*>(this)->Register(
        reinterpret_cast<unsigned int*>(&s_classInfo),
        reinterpret_cast<unsigned int*>(&Messages::CharGenUpdateBeardMessage::s_classInfo),
        reinterpret_cast<unsigned int>(h));
}
