// These verified headers describe independent legacy declaration families.
// Keep their incompatible container and base declarations in separate scopes.
#define std ObserverStd
#define Messages ObserverMessages
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#undef Messages
#undef std

#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

#define std RegistryStd
#define Messages RegistryMessages
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)
#undef Messages
#undef std

#define Messages ReceiverMessages
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#undef Messages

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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class PRCGUIShared : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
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
