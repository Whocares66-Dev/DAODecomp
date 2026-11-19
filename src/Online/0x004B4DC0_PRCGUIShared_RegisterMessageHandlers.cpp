class MessageRegistry {
public:
    static void* Get();
};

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

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int unk4;
    int unk8;
    int unkC;
    int unk10;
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
class AttrA {
public:
    virtual void* GetOwner();
    virtual ~AttrA();
};

class AttrB {
public:
    virtual ~AttrB();
};

class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    int unk8;
};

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
    void RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    void RegisterHandler_BuyDownloadMessage();
    void RegisterHandler_InstallContentMessage();
    void RegisterHandler_DisplayInformationDialogMessage();
    void RegisterHandler_RetryDownloadOrInstallMessage();
    void RegisterHandler_OpenTechnicalHelpMessage();
    void RegisterHandler_SetOfferSeenMessage();
    void RegisterHandler_SetAddInSeenMessage();
    void RegisterHandler_UpdateGameMessage();
};

// FUNCTION: 0x004B4DC0
void PRCGUIShared::RegisterMessageHandlers()
{
    PRCGUIShared* self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_RefreshBalanceAndEntitlementsMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_BuyDownloadMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_InstallContentMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_DisplayInformationDialogMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_RetryDownloadOrInstallMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_OpenTechnicalHelpMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_SetOfferSeenMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_SetAddInSeenMessage();
    self = (PRCGUIShared*)MessageRegistry::Get();
    self->RegisterHandler_UpdateGameMessage();
}
