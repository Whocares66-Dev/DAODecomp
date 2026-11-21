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
}

class CharGenSelectSpecializationMessage : public Messages::GameMessage {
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
    void RegisterHandler_CharGenSelectSpecializationMessage();
    bool HandleMessage_CharGenSelectSpecializationMessage(void* msg);
};
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUICharGen::*fn)(void*);
    MemberFunctionMessageHandler(bool (GUI::GUICharGen::*f)(void*)) : fn(f) {}
};
}
}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* handler);
};

// FUNCTION: 0x00737BD0
void GUI::GUICharGen::RegisterHandler_CharGenSelectSpecializationMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICharGen::HandleMessage_CharGenSelectSpecializationMessage);

    if ((CharGenSelectSpecializationMessage::GetType::s_guard & 1) == 0) {
        CharGenSelectSpecializationMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenSelectSpecializationMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = (Messages::ClassInfo*)GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUICharGen::s_classInfo, &CharGenSelectSpecializationMessage::s_classInfo, h);
}
