#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "RetryDownloadOrInstallMessage.h"  // verified class header (tools/adopt.py)
struct ClassInfo { int unk0; void* parent; };

namespace Messages {


class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}
namespace SmartData {
class AttrA { public: virtual void* GetOwner(); virtual ~AttrA(); };
class AttrB { public: virtual ~AttrB(); };
class Attribute : public AttrA, public AttrB { public: virtual ~Attribute(); int unk8; };
class SmartObject : public Messages::MessageObserver, public Attribute {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}



class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~PRCGUIShared();
    static void* StaticClassInfo();
    bool HandleMessage_RetryDownloadOrInstallMessage(const RetryDownloadOrInstallMessage&);
    void RegisterHandler_RetryDownloadOrInstallMessage();
};

typedef bool (PRCGUIShared::*RetryPmf)(const RetryDownloadOrInstallMessage&);

namespace Messages { namespace Private {
class MessageHandler {
public:
    virtual ~MessageHandler();
};
class MemberFunctionMessageHandler : public MessageHandler {
public:
    union { RetryPmf fn; struct { int a, b; } raw; };
    MemberFunctionMessageHandler(RetryPmf f) : fn(f) {}
};
}}

class MessageRegistry {
public:
    void Register(void* a, void* b, void* c);
};

void* operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

// FUNCTION: 0x004B3F90
void PRCGUIShared::RegisterHandler_RetryDownloadOrInstallMessage()
{
    void* mem = operator_new(0x10);
    Messages::Private::MemberFunctionMessageHandler* h;
    if (mem != 0) {
        h = new (mem) Messages::Private::MemberFunctionMessageHandler(&PRCGUIShared::HandleMessage_RetryDownloadOrInstallMessage);
    } else {
        h = 0;
    }
    if ((RetryDownloadOrInstallMessage::GetType::s_guard & 1) == 0) {
        RetryDownloadOrInstallMessage::GetType::s_guard |= 1;
        RetryDownloadOrInstallMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), &RetryDownloadOrInstallMessage::s_classInfo, h);
}
