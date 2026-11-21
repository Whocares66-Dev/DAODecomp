#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
class MessageRegistry {
public:
    void Register(void* guiClass, void* msgClass, void* handler);
};

namespace Messages {
struct MessageClassNode {
    int unk0;
    void* parent;
};
class Message {
public:
    static MessageClassNode s_classInfo;
};

}

class CameraPresetMessage;

namespace SmartData {
class SmartObject {
public:
};
}

namespace GUI {
struct ClassNode {
    int unk0;
    void* parent;
};

struct SecondBase {
};

class __multiple_inheritance GUIPaperdoll : public SmartData::SmartObject, public SecondBase {
public:
    void RegisterHandler_SetCameraPresetMessage();
    void RegisterMessageHandlers();
    bool HandleMessage_SetCameraPresetMessage(CameraPresetMessage* msg);
    static ClassNode s_classInfo;
    struct GetClassInfo {
        static int s_guard;
    };
    __forceinline static void* GetClassInfoInline() {
        if ((GetClassInfo::s_guard & 1) == 0) {
            GetClassInfo::s_guard = GetClassInfo::s_guard | 1;
            s_classInfo.parent = &Messages::MessageReceiver::s_classInfo;
        }
        return &s_classInfo;
    }
};
ClassNode GUIPaperdoll::s_classInfo;
int GUIPaperdoll::GetClassInfo::s_guard;
}

namespace Messages {
namespace Private {
class MemberFunctionMessageHandler {
public:
    MemberFunctionMessageHandler(bool (GUI::GUIPaperdoll::*f)(CameraPresetMessage*)) : fn_(f) {}
    virtual ~MemberFunctionMessageHandler();
    virtual void Handle(void* message);
    bool (GUI::GUIPaperdoll::*fn_)(CameraPresetMessage*);
};
}
}

class SetCameraPresetMessage {
public:
    static Messages::MessageClassNode s_classInfo;
    __forceinline static void* GetType() {
        static unsigned s_guard;
        if ((s_guard & 1) == 0) {
            s_guard = s_guard | 1;
            s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        return &s_classInfo;
    }
};
Messages::MessageClassNode SetCameraPresetMessage::s_classInfo;

// FUNCTION: 0x007B4AF0
void GUI::GUIPaperdoll::RegisterHandler_SetCameraPresetMessage()
{
    Messages::Private::MemberFunctionMessageHandler* h = new Messages::Private::MemberFunctionMessageHandler(&GUI::GUIPaperdoll::HandleMessage_SetCameraPresetMessage);
    SetCameraPresetMessage::GetType();
    GetClassInfoInline();
    ((MessageRegistry*)this)->Register(&GUI::GUIPaperdoll::s_classInfo, &SetCameraPresetMessage::s_classInfo, h);
}
