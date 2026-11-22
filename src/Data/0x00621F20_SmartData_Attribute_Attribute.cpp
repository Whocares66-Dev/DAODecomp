#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo {};
}
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};

class ObserverNotification {
public:
    ObserverNotification(void*) {}
    virtual ~ObserverNotification() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    int unk08;
    T value;
};

inline void* InitializeAttribute(void* owner, void* value)
{
    Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, PointerMemberLookup, InternalStorage, ObserverNotification>*)owner;
    self->value = *(GUI::GUICommunityFeatures::GUIAchievementInfo**)value;
    self->unk08 = 0;
    return owner;
}
}

// FUNCTION: 0x00621F20
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value)
    : IAttribute(), ObserverNotification(SmartData::InitializeAttribute(this, value))
{
}
