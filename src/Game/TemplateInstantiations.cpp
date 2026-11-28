#include "CreatureProperty.h" // verified class header (tools/adopt.py)
#include <windows.h>
#include "AcquireItemMessage.h" // verified class header (tools/adopt.py)

namespace SmartData
{
template <class T> class Attribute
{
  public:
    void *owner;
    int unk4[3];
    unsigned char GetByte_0xC();
};
} // namespace SmartData

class CCParty
{
  public:
    char pad0[0xa4];
    SmartData::Attribute<bool> holdPositions;
    bool HandleMessage_ToggleHoldPartyMessage(void *message);
};

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    virtual void vf00();
    T *begin;
    T *end;
    int unkC;
    static T s_default;
    unsigned int size() const
    {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T &operator[](unsigned int n)
    {
        if (!(n < size()))
            _invalid_parameter_noinfo();
        return *(begin + n);
    }
    __forceinline T *Ptr(unsigned int index)
    {
        if (index < size())
            return &(*this)[index];
        return &s_default;
    }
};
} // namespace ECBase

typedef ECBase::ECDynArray<CreatureProperty *> PropArray;

class CreatureProperties : public PropArray
{
  public:
    float GetTotal(unsigned int id);
    CreatureProperty **GetProperty(unsigned int index);
    PropArray heroicProperties;
    bool dirty;
    static PropArray s_partyProperties;
};

class Core
{
  public:
    template <class T> bool VectorContains(T *value);
};

class CCItem
{
  public:
    int pad0[0x6EC / 4];
    Core reservations;
    bool HasReservation(unsigned int creatureId);
};

namespace Messages
{

class MessageRegistry
{
  public:
    void Register(void *a, void *b, void *c);
};
} // namespace Messages

class CCObjectStub
{
  public:
    virtual void vf00();
};

class ItemPossessorStub
{
  public:
    int unk;
};

class __multiple_inheritance CCPlaceable : public CCObjectStub, public ItemPossessorStub
{
  public:
    int pad0[0x120 / 4];
    int position[0x10 / 4];
    int orientation[0x10 / 4];
    bool HandleMessage_AcquireItemMessage(void *msg);
    static void *StaticClassInfo();
    void RegisterHandler_AcquireItemMessage();
};

namespace Messages
{
namespace Private
{
template <class T, class M, bool (T::*F)(void *)> class MemberFunctionMessageHandler
{
  public:
    virtual ~MemberFunctionMessageHandler()
    {
    }
    bool (T::*fn)(void *);
    MemberFunctionMessageHandler() : fn(F)
    {
    }
};
} // namespace Private
} // namespace Messages

// From src/Game/0x0062F1F0_CCParty_HandleMessage_ToggleHoldPartyMessage.cpp
// FUNCTION: 0x0062F1F0
bool CCParty::HandleMessage_ToggleHoldPartyMessage(void *message)
{
    SmartData::Attribute<bool> *attr = &this->holdPositions;
    void **owner = (void **)attr->owner;
    unsigned char b = attr->GetByte_0xC();
    typedef void(__thiscall * SetFn)(void *self, bool hold);
    SetFn fn = (SetFn)owner[21];
    fn(attr, b == 0);
    return true;
}

// From src/Game/0x006435C0_CreatureProperties_GetTotal.cpp
// FUNCTION: 0x006435C0
float CreatureProperties::GetTotal(unsigned int id)
{
    if (id < 1000 && id < size() && *Ptr(id))
    {
        return (*GetProperty(id))->GetTotal();
    }
    else if (id >= 1000 && id < 2000 && id - 1000 < heroicProperties.size() &&
             *((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))
    {
        return (*((CreatureProperties *)&heroicProperties)->GetProperty(id - 1000))->GetTotal();
    }
    else if (id >= 2000 && id - 2000 < s_partyProperties.size() && *s_partyProperties.Ptr(id - 2000))
    {
        return (*((CreatureProperties *)&s_partyProperties)->GetProperty(id - 2000))->GetTotal();
    }
    return 0.0f;
}

// From src/Game/0x006AE360_CCItem_HasReservation.cpp
// FUNCTION: 0x006AE360
bool CCItem::HasReservation(unsigned int creatureId)
{
    return reservations.VectorContains<unsigned int>(&creatureId);
}

// From src/Game/0x0074FDB0_CCPlaceable_RegisterHandler_AcquireItemMessage.cpp
// FUNCTION: 0x0074FDB0
void CCPlaceable::RegisterHandler_AcquireItemMessage()
{
    Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage,
                                                    &CCPlaceable::HandleMessage_AcquireItemMessage> *h =
        new Messages::Private::MemberFunctionMessageHandler<CCPlaceable, AcquireItemMessage,
                                                            &CCPlaceable::HandleMessage_AcquireItemMessage>();
    if ((AcquireItemMessage::GetType::s_guard & 1) == 0)
    {
        AcquireItemMessage::GetType::s_guard |= 1;
        if ((Messages::GameMessage::GetType::s_guard & 1) == 0)
        {
            Messages::GameMessage::GetType::s_guard |= 1;
            Messages::GameMessage::s_classInfo.parent = &Messages::Message::s_classInfo;
        }
        AcquireItemMessage::s_classInfo.parent = &Messages::GameMessage::s_classInfo;
    }
    ((Messages::MessageRegistry *)this)->Register(StaticClassInfo(), &AcquireItemMessage::s_classInfo, h);
}
