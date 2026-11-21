#include "GUI/IPaperdollLister.h"  // verified class header (tools/adopt.py)
namespace Messages {
struct ClassInfo {
    int unk0;
    ClassInfo* parent;
};

class Message {
public:
    static ClassInfo s_classInfo;
};

class GameMessage : public Message {
public:
    static ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace Private {
template<class C, class M, bool (C::*F)(const M&)>
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (C::*fn)(const M&);
    MemberFunctionMessageHandler() : fn(F) {}
};
}
}

class CharGenSelectBackgroundMessage : public Messages::GameMessage {
public:
    static Messages::ClassInfo s_classInfo;
    struct GetType {
        static unsigned s_guard;
    };
};

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
};



class __multiple_inheritance GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct GetClassInfo {
        static unsigned s_guard;
    };
    static Messages::ClassInfo s_classInfo;
    void RegisterHandler_CharGenSelectBackgroundMessage();
    bool HandleMessage_CharGenSelectBackgroundMessage(const CharGenSelectBackgroundMessage& msg);
};
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* handler);
};

// FUNCTION: 0x00737C80
void GUI::GUICharGen::RegisterHandler_CharGenSelectBackgroundMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<GUICharGen, CharGenSelectBackgroundMessage, &GUICharGen::HandleMessage_CharGenSelectBackgroundMessage> Handler;
    Handler* h = new Handler();

    if ((CharGenSelectBackgroundMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectBackgroundMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectBackgroundMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectBackgroundMessage::s_classInfo, h);
}
