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
    ObserverNotification() {}
    virtual ~ObserverNotification() {}
};

class IAttribute {
public:
    IAttribute(void* value);
    virtual void FindMember() = 0;
    virtual ~IAttribute();
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public ObserverNotification {
public:
    Attribute(void* value);
    virtual void FindMember();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    int unk08;
    T value;
};

inline IAttribute::IAttribute(void* value)
{
    Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, PointerMemberLookup, InternalStorage, ObserverNotification>* self =
        (Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, PointerMemberLookup, InternalStorage, ObserverNotification>*)this;
    self->value = *(GUI::GUICommunityFeatures::GUIAchievementInfo**)value;
    self->unk08 = 0;
}
}

// FUNCTION: 0x00621F20
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Attribute(void* value)
    : IAttribute(value)
{
}
