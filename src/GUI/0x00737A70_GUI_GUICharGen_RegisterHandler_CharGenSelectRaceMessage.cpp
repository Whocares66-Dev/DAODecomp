#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
namespace GUI { class GUICharGen; }

namespace Messages {
struct ClassNode { int id; ClassNode* parent; };
class Message { public: static ClassNode s_classInfo; };
class GameMessage : public Message { public: static ClassNode s_classInfo; struct GetType { static unsigned s_guard; }; };
}

class CharGenSelectRaceMessage : public Messages::GameMessage {
public:
    static Messages::ClassNode s_classInfo;
    struct GetType { static unsigned s_guard; };
};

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
    void RegisterHandler_CharGenSelectRaceMessage();
    bool HandleMessage_CharGenSelectRaceMessage(const CharGenSelectRaceMessage& msg);
};
}

namespace Messages { namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICharGen::*f)(const CharGenSelectRaceMessage&)) : fn(f) {}
    bool (GUI::GUICharGen::*fn)(const CharGenSelectRaceMessage&);
};
} }

class MessageRegistry {
public:
    void Register(Messages::ClassNode* owner, Messages::ClassNode* msgClass, void* handler);
};

void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x00737A70
void GUI::GUICharGen::RegisterHandler_CharGenSelectRaceMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h;
    void* mem = operator_new(0x10);
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&GUICharGen::HandleMessage_CharGenSelectRaceMessage);
    } else {
        h = 0;
    }
    if ((CharGenSelectRaceMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectRaceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectRaceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassNode*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectRaceMessage::s_classInfo, h);
}
