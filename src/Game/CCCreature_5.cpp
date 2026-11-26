#include "CCCreature.h"
#include "dao_vc8_intrin.h"
#include "CClientExoApp.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "CItem.h"  // verified class header (tools/adopt.py)
#include "MessageRegistry.h"
#include "DisplayFloatyMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/Attribute.h"

class LookAt {
public:
    void SetNeutralOffset(float yaw, float pitch);
};

#pragma intrinsic(_ReadWriteBarrier)

class Combat {
public:
    int MergeAttackResults(int a, int b);
};

class CCCombatData {
public:
    int pad0[0x5C / 4];
    int weaponStyle;   // 0x5C
};


// stand-in body of 0x006A3C30 (already matched elsewhere)
int CCCreature::GetWeaponStyle()
{
    CCCombatData* pCVar1 = combatData;
    if (pCVar1 != 0) {
        return pCVar1->weaponStyle;
    }
    return 0;
}

class CCItem {
public:
    int pad0[0x440 / 4];
    CItem itemBase;  // 0x440
};




extern CClientExoApp* g_clientExoApp;
extern CRules* g_rules;

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_DisplayFloatyMessage(const DisplayFloatyMessage& message);
    void RegisterHandler_DisplayFloatyMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, DisplayFloatyMessage, &CCCreature::HandleMessage> DisplayFloatyHandler;

template<> inline DisplayFloatyHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const DisplayFloatyMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_DisplayFloatyMessage;
}

extern "C" void __cdecl _invalid_parameter_noinfo();



class Property {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual float GetMaxValue();
};

class CreatureProperties {
public:
    int unk0;
    Property** begin;
    Property** end;
    unsigned int size() const { return begin == 0 ? 0 : (unsigned int)(end - begin); }
    Property*& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(begin + n);
    }
    void* GetProperty(unsigned int index);
    Property** AtI(unsigned int n)
    {
        if (n < size())
            return &(*this)[n];
        return &dflt;
    }
    static Property* dflt;
};

__forceinline bool NotNull(Property** p) { return *p != 0; }

class CCCreatureStats {
public:
    char pad0[0x190];
    CreatureProperties properties;   // 0x190
};

// From src/Game/0x0069EAC0_CCCreature_SetLookAtOffset.cpp
// FUNCTION: 0x0069EAC0
void CCCreature::SetLookAtOffset(float yaw, float pitch)
{
    GetLookAt()->SetNeutralOffset(yaw, pitch);
}

// From src/Game/0x006A40D0_CCCreature_GetSwingResults.cpp
// FUNCTION: 0x006A40D0
bool CCCreature::GetSwingResults(int* result, int* wieldMask)
{
    unsigned mainType = 0;
    unsigned offType = 0;
    void* mainRec = GetMainHandAttackRecord();
    if (mainRec != 0)
    {
        mainType = *(int*)mainRec;
    }
    void* offRec = GetOffHandAttackRecord();
    if (offRec != 0)
    {
        offType = *(int*)offRec;
    }
    if (mainType != 0 || offType != 0)
    {
        _ReadWriteBarrier();
        if (mainType != 4 && offType != 4)
    {
        if (mainType == 2)
        {
            mainType = 1;
        }
        if (offType == 2)
        {
            offType = 1;
        }
        *wieldMask = 3;
        if (GetWeaponStyle() == 2)
        {
            unsigned mask = (offType == 9);
            mask |= (offType == 3);
            mask |= (offType == 1);
            mask += mask;
            mask |= (mainType == 9);
            mask |= (mainType == 3);
            mask |= (mainType == 1);
            *wieldMask = mask;
        }
        Combat* combat = (Combat*)this;
        int merged = combat->MergeAttackResults(mainType, offType);
        *result = merged;
        return true;
    }
    }
    return false;
}

// From src/Game/0x006A8770_CCCreature_GetHandWeaponStrengthModifier.cpp
// FUNCTION: 0x006A8770
float CCCreature::GetHandWeaponStrengthModifier(int hand)
{
    float value = 0.0f;
    void* mainHand;
    void* offHand;
    GetHandItems(&mainHand, &offHand);
    CCItem* item;
    if (hand == 1)
    {
        item = g_clientExoApp->GetItemById((unsigned int)mainHand);
    }
    else
    {
        item = g_clientExoApp->GetItemById((unsigned int)offHand);
    }
    if (item != 0)
    {
        unsigned short row = item->itemBase.baseItemRow;
        if (!g_rules->GetFloat(6, row, 0x1772174c, &value))
        {
            return 0.0f;
        }
    }
    return value;
}

// From src/Game/0x006AA230_CCCreature_RegisterHandler_DisplayFloatyMessage.cpp
// FUNCTION: 0x006AA230
void Registration::CCCreature::RegisterHandler_DisplayFloatyMessage()
{
    DisplayFloatyHandler* h = (DisplayFloatyHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) DisplayFloatyHandler();
    } else {
        h = 0;
    }
    if ((DisplayFloatyMessage::GetType::s_guard & 1) == 0) {
        DisplayFloatyMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        DisplayFloatyMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&DisplayFloatyMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x006AB530_CCCreature_GetMaxHealth.cpp
// FUNCTION: 0x006AB530
int CCCreature::GetMaxHealth()
{
    if (stats.Get() != 0)
    {
        CreatureProperties* props = &stats.Get()->properties;
        float value;
        if (7 < props->size() && *props->AtI(7) != 0)
            value = (*(Property**)props->GetProperty(7))->GetMaxValue();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}
