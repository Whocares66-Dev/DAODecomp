// Candidate for 0x005DB540 CClientExoApp::RegisterHandler_GUIDialogResultMessage.

void* __cdecl operator_new(unsigned int size);

namespace Messages {
class Message { public: static struct ClassInfoStub { int unk0; void* parent; } s_classInfo; };
namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
    int unk4;
};
}
}

namespace GUIDialogResultMessage {
struct ClassInfo { int unk0; void* parent; };
extern ClassInfo s_classInfo;
namespace GetType { extern unsigned int s_guard; }
}

class MessageRegistry {
public:
    void Register(void* info, void* cls, void* handler);
};

class GUIDialogResultMessageT;

struct BaseA { virtual void a0(); };
struct BaseB { virtual void b0(); };
class CClientExoApp : public BaseA, public BaseB {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    void RegisterHandler_GUIDialogResultMessage();
    bool HandleMessage_GUIDialogResultMessage(const GUIDialogResultMessageT&);
    static void* __cdecl StaticClassInfo();
};

namespace Messages { namespace Private {
template<class T, class M, bool (T::*F)(const M&)>
class MemberFunctionMessageHandler : public MessageHandler {
public:
    MemberFunctionMessageHandler() : fn(F) {}
    bool (T::*fn)(const M&);
};
}}

__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x005DB540
void CClientExoApp::RegisterHandler_GUIDialogResultMessage()
{
    typedef Messages::Private::MemberFunctionMessageHandler<CClientExoApp, GUIDialogResultMessageT, &CClientExoApp::HandleMessage_GUIDialogResultMessage> H;
    H* h = (H*)operator_new(0x10);
    if (h != 0) {
        h = new (h) H();
    } else {
        h = 0;
    }
    if (!(GUIDialogResultMessage::GetType::s_guard & 1)) {
        GUIDialogResultMessage::GetType::s_guard |= 1;
        GUIDialogResultMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    MessageRegistry* r = (MessageRegistry*)this;
    r->Register(CClientExoApp::StaticClassInfo(), &GUIDialogResultMessage::s_classInfo, h);
}
