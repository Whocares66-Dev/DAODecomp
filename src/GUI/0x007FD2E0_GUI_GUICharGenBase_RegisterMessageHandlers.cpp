#include "GUI/GUIScene.h"
#include "GUI/GUICharGenBase.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "MessageRegistry.h"  // verified class header (tools/adopt.py)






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
