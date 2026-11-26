#include "CCCreature.h"
#include "CCObject.h"
#include "Command.h"
#include "MessageRegistry.h"
#include "AcquireAllItemsMessage.h"
#include "Messages/Private/MemberFunctionMessageHandler.h"
#include "SmartData/Attribute.h"
#include "Stub.h"
#include "ClassRank.h"

class LookAt {
public:
    void Update(float dt);
};

class PortraitRenderer {
public:
    ~PortraitRenderer();
};

// LTCG: the exe knows InPartyByte (0x0069F140) leaves ecx alone; a visible out-of-line body gives the compiler the same knowledge.
__declspec(noinline) bool CCCreature::InPartyByte() { return unkC95; }

namespace Registration {
class CCCreature : public ::CCCreature {
public:
    static unsigned int* StaticClassInfo();
    bool HandleMessage_AcquireAllItemsMessage(const AcquireAllItemsMessage& message);
    void RegisterHandler_AcquireAllItemsMessage();
};
}

inline Messages::Private::MessageHandler::MessageHandler() {}

typedef Messages::Private::MemberFunctionMessageHandler<
    CCCreature, AcquireAllItemsMessage, &CCCreature::HandleMessage> AcquireAllItemsMessageHandler;

template<> inline AcquireAllItemsMessageHandler::MemberFunctionMessageHandler()
{
    typedef bool (Registration::CCCreature::*Callback)(const AcquireAllItemsMessage&);
    *reinterpret_cast<Callback*>(&handlerFn) = &Registration::CCCreature::HandleMessage_AcquireAllItemsMessage;
}

extern "C" void __cdecl _invalid_parameter_noinfo();



class Property {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual float GetValue();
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

class CCItem {
public:
    char pad0[0x680];
    Stub properties;  // 0x680
    bool AddProperty(int propertyId, int power, int effectId, int vfxId);
    void ApplyProperty(void* target, void* item, int index);
};

template<> inline __declspec(noinline) void std::vector<ClassRank*>::_Tidy()
{
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myfirst = 0;
    _Mylast = 0;
    _Myend = 0;
}

template<> inline ECBase::ECDynArray<ClassRank*>::~ECDynArray() {}

// From src/Game/0x0069EAF0_CCCreature_UpdateLookAt.cpp
// FUNCTION: 0x0069EAF0
void CCCreature::UpdateLookAt(float dt)
{
    if (lookAtEnabled)
    {
        if (GetLookAt())
        {
            GetLookAt()->Update(dt);
        }
    }
}

// From src/Game/0x0069F470_CCCreature_ReleasePortrait.cpp
// FUNCTION: 0x0069F470
bool CCCreature::ReleasePortrait()
{
    if (portraitRenderer != 0)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    return true;
}

// From src/Game/0x006A8D10_CCCreature_CanBePushedAside.cpp
// FUNCTION: 0x006A8D10
bool CCCreature::CanBePushedAside()
{
    if (IsControlled() && IsInCombat())
        return false;
    if (InPartyByte())
    {
        Command* cmd = reinterpret_cast<Command*>(GetCurrentCommand());
        if (commandQueue.empty())
        {
            if (cmd != 0 && cmd->type != 0x0e && cmd->type != 0x0d)
                return false;
            return true;
        }
    }
    return false;
}

// From src/Game/0x006AA130_CCCreature_RegisterHandler_AcquireAllItemsMessage.cpp
// FUNCTION: 0x006AA130
void Registration::CCCreature::RegisterHandler_AcquireAllItemsMessage()
{
    AcquireAllItemsMessageHandler* h = (AcquireAllItemsMessageHandler*)::operator new(0x10);
    if (h != 0) {
        new (h) AcquireAllItemsMessageHandler();
    } else {
        h = 0;
    }
    if ((AcquireAllItemsMessage::GetType::s_guard & 1) == 0) {
        AcquireAllItemsMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0) {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireAllItemsMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((MessageRegistry*)this)->Register(StaticClassInfo(), (unsigned int*)&AcquireAllItemsMessage::s_classInfo, (unsigned int)h);
}

// From src/Game/0x006AB4B0_CCCreature_GetHealth.cpp
// FUNCTION: 0x006AB4B0
int CCCreature::GetHealth()
{
    if (stats.Get() != 0)
    {
        CreatureProperties* props = &stats.Get()->properties;
        float value;
        if (7 < props->size() && *props->AtI(7) != 0)
            value = (*(Property**)props->GetProperty(7))->GetValue();
        else
            value = 0.0f;
        return (int)value;
    }
    return 0;
}

// From src/Game/0x006AC9A0_CCCreature_ForScript_AddItemProperty.cpp
// FUNCTION: 0x006AC9A0
void CCCreature::ForScript_AddItemProperty(CCItem* item, int propertyId, int power)
{
    if (item->AddProperty(propertyId, power, -1, -1) == true)
    {
        int* range = (int*)item->properties.GetAddress_0xC();
        int count;
        if (range[1] == 0)
        {
            count = 0;
        }
        else
        {
            count = (range[2] - range[1]) >> 4;
        }
        item->ApplyProperty(this, item, count - 1);
    }
}

// From src/Game/0x006B1560_CCCreature_ForScript_GetClassRank.cpp
// FUNCTION: 0x006B1560
int CCCreature::ForScript_GetClassRank(int classId)
{
    ECBase::ECDynArray<ClassRank*> list(*classRanks.GetValueAddress());
    ClassRank** first = static_cast<ClassRank** volatile&>(list.RawFirstRef());
    unsigned int count;
    if (!first)
        count = 0;
    else
        count = (unsigned int)(list.RawLast() - first);
    unsigned int i = 0;
    while (i < count) {
        ClassRank* p = *(first && i < (unsigned int)(list.RawLast() - first)
            ? first + (i < (unsigned int)(list.RawLast() - first) ? i : 0)
            : &ECBase::ECDynArray<ClassRank*>::s_default);
        if (!p) {
            ++i;
            continue;
        }
        if (p->classId.Get() == (unsigned int)classId) {
            int r = (int)p->rank.Get();
            return r;
        }
        ++i;
    }
    return 0;
}
