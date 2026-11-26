#include "SmartData/Attribute.h"
#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "CCCreature.h"
#include "SwitchWeaponSetMessage.h"
#include "MessageRegistry.h"
#include "Messages/Private/MessageHandler.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

class CreatureProperties {
public:
    char pad0[4];
    CreatureProperty** first;        // +0x04
    CreatureProperty** last;         // +0x08
    char pad1[0x20 - 0x0C];
    unsigned char dirty;  // +0x20
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    CreatureProperty*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    CreatureProperty** GetPtr(unsigned int index) {
        if (index < size()) return &(*this)[index];
        return 0;
    }
    CreatureProperty** GetProperty(int id);
};

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;  // 0x190
};

extern unsigned int DAT_00C1D264; // Messages::GameMessage type-initialization guard

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    bool HandleMessage_SwitchWeaponSetMessage(const SwitchWeaponSetMessage& msg);
    static void* StaticClassInfo();
    void RegisterHandler_SwitchWeaponSetMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}
typedef Messages::Private::MemberFunctionMessageHandler<CCCreature,
    SwitchWeaponSetMessage, &CCCreature::HandleMessage> Handler;
template<> inline Handler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const SwitchWeaponSetMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_SwitchWeaponSetMessage;
}

class CCCombatData {
public:
    int combatState;  // 0x00
};

class AttrBool {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void Set(bool value);  // slot 21 (+0x54)
    int unk_pad[3];  // sizeof(AttrBool) = 0x10
};

// From src/Game/0x006AD130_CCCreature_ForScript_Engine_SetImmortal.cpp
// FUNCTION: 0x006AD130
void CCCreature::ForScript_Engine_SetImmortal(int value)
{
    immortal = value;
    float f = value ? 1.0f : 0.0f;
    CreatureProperties* props = &stats.Get()->properties;
    if (props->size() > 7) {
        CreatureProperty** p = props->GetPtr(7);
        if (*p != 0) {
            CreatureProperty** h = props->GetProperty(7);
            (*h)->SetMinimumCurrent(f);
        }
    }
    props->dirty = 1;
}

// From src/Game/0x006AD5F0_CCCreature_RegisterHandler_SwitchWeaponSetMessage.cpp
// FUNCTION: 0x006AD5F0
void Registration::CCCreature::RegisterHandler_SwitchWeaponSetMessage()
{
    Handler* h;
    void* mem = ::operator new(0x10);
    if (mem != 0) {
        h = new (mem) Handler();
    } else {
        h = 0;
    }
    if ((SwitchWeaponSetMessage::GetType::s_guard & 1) == 0) {
        SwitchWeaponSetMessage::GetType::s_guard |= 1;
        if ((DAT_00C1D264 & 1) == 0) {
            DAT_00C1D264 |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        SwitchWeaponSetMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register((unsigned int*)StaticClassInfo(),
        (unsigned int*)&SwitchWeaponSetMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x006AE0A0_CCCreature_SetCombatState.cpp
// FUNCTION: 0x006AE0A0
void CCCreature::SetCombatState(int state)
{
    CCCombatData* cd = combatData;
    if (cd->combatState != state)
    {
        cd->combatState = state;
        if (state == 1)
            EnterCombat();
        else
            LeaveCombat();
        UpdateAILevel();
        inCombatAttribute.Set(state == 1);
    }
}
