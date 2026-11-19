struct ClassInfo {
    int id;
    ClassInfo* parent;
};

void* operator_new(unsigned int size);

namespace GUI {
class GUIScene {
public:
    static void* GetClassInfo();
};
class GUICharGenBase {
public:
    static ClassInfo s_classInfo;
    virtual ~GUICharGenBase() {}
};
class IPaperdollLister {
public:
    virtual ~IPaperdollLister() {}
    virtual void OnPaperdollChanged() = 0;
};
class GUICharGen : public GUICharGenBase, public IPaperdollLister {
public:
    static ClassInfo s_classInfo;
    char pad0[0x110];
    bool HandleMessage_CharGenUploadInfoMessage(void* msg);
    void RegisterHandler_CharGenUploadInfoMessage();
};
}

namespace Messages {
class Message {
public:
    static ClassInfo s_classInfo;
};
class GameMessage {
public:
    static ClassInfo s_classInfo;
};
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler() {}
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUICharGen::*f)(void*)) : fn(f) {}
    int unk4;
    bool (GUI::GUICharGen::*fn)(void*);
};
}
}

class MessageRegistry {
public:
    void Register(ClassInfo* guiInfo, ClassInfo* uploadInfo, Messages::Private::MemberFunctionMessageHandler* handler);
};

class CharGenUploadInfoMessage {
public:
    static ClassInfo s_classInfo;
};

extern int DAT_00c36b00;
extern int DAT_00c1d264;
extern int DAT_00c36b48;
extern int DAT_00c369a8;

// FUNCTION: 0x00737F40
void GUI::GUICharGen::RegisterHandler_CharGenUploadInfoMessage() {
    Messages::Private::MemberFunctionMessageHandler* h =
        new Messages::Private::MemberFunctionMessageHandler(&GUI::GUICharGen::HandleMessage_CharGenUploadInfoMessage);
    if ((DAT_00c36b00 & 1) == 0) {
        DAT_00c36b00 |= 1;
        if ((DAT_00c1d264 & 1) == 0) {
            DAT_00c1d264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        CharGenUploadInfoMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    if ((DAT_00c36b48 & 1) == 0) {
        DAT_00c36b48 |= 1;
        if ((DAT_00c369a8 & 1) == 0) {
            DAT_00c369a8 |= 1;
            GUI::GUICharGenBase::s_classInfo.parent = (ClassInfo*)GUI::GUIScene::GetClassInfo();
        }
        GUI::GUICharGen::s_classInfo.parent = &GUI::GUICharGenBase::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(&GUI::GUICharGen::s_classInfo, &CharGenUploadInfoMessage::s_classInfo, h);
}
