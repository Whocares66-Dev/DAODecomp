#include "MessageRegistry.h"  // verified class header (tools/adopt.py)


namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    char pad0[0xBC - 0x04];
};

class GUICharGenBase : public GUI::GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    void RegisterHandler_ResetMessage();
    void RegisterHandler_CharGenEndMessage();
    void RegisterHandler_CharGenAssignAttributeMessage();
    void RegisterHandler_CharGenAssignAbilityMessage();
    void RegisterHandler_AutoLevelUpMessage();
};
}

// FUNCTION: 0x007FD2E0
void GUI::GUICharGenBase::RegisterMessageHandlers()
{
    static unsigned char s_registered;
    if (s_registered != 0) {
        return;
    }
    s_registered = 1;
    GUICharGenBase* self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_ResetMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenEndMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAttributeMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_CharGenAssignAbilityMessage();
    self = (GUICharGenBase*)MessageRegistry::Get();
    self->RegisterHandler_AutoLevelUpMessage();
}
