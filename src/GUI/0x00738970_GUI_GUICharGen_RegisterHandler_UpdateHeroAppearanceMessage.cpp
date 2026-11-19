void* operator_new(unsigned int size);

namespace Messages {

class MessageRegistry {
public:
    void Register(void* a, void* b, void* handler);
};

class Message {
public:
    struct ClassNode { int unk0; void* parent; char pad[8]; };
    static ClassNode s_classInfo;
};

class GameMessage : public Message {
public:
    struct GetType { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; char pad[8]; };
    static ClassNode s_classInfo;
};

}

namespace GUI {

class GUIScene {
public:
    static void* GetClassInfo();
};

class GUICharGenBase : public GUIScene {
public:
    struct GetClassInfo { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; char pad[8]; };
    static ClassNode s_classInfo;
};

class IPaperdollLister {
public:
    virtual ~IPaperdollLister() {}
    virtual void OnPaperdollChanged() = 0;
};

class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    struct GetClassInfo { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; char pad[8]; };
    static ClassNode s_classInfo;
    void RegisterHandler_UpdateHeroAppearanceMessage();
    bool HandleMessage_UpdateHeroAppearanceMessage(void* msg);
};

}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICharGen::*f)(void*)) : fn(f) {}
    virtual ~MemberFunctionMessageHandler() {}
    bool (GUI::GUICharGen::*fn)(void*);
};
}
}

class UpdateHeroAppearanceMessage : public Messages::GameMessage {
public:
    struct GetType { static unsigned s_guard; };
    struct ClassNode { int unk0; void* parent; char pad[8]; };
    static ClassNode s_classInfo;
};

// FUNCTION: 0x00738970
void GUI::GUICharGen::RegisterHandler_UpdateHeroAppearanceMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICharGen::HandleMessage_UpdateHeroAppearanceMessage);
    if ((UpdateHeroAppearanceMessage::GetType::s_guard & 1) == 0) {
        UpdateHeroAppearanceMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        UpdateHeroAppearanceMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((GUICharGen::GetClassInfo::s_guard & 1) == 0) {
        GUICharGen::GetClassInfo::s_guard |= 1;
        if ((GUICharGenBase::GetClassInfo::s_guard & 1) == 0) {
            GUICharGenBase::GetClassInfo::s_guard |= 1;
            GUICharGenBase::s_classInfo.parent = GUI::GUIScene::GetClassInfo();
        }
        GUICharGen::s_classInfo.parent = &GUICharGenBase::s_classInfo;
    }
    void* gc = &GUICharGen::s_classInfo;
    ((Messages::MessageRegistry*)this)->Register(gc,
                                                 &UpdateHeroAppearanceMessage::s_classInfo, h);
}
