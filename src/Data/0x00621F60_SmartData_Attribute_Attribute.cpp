namespace GUI {
namespace GUICommunityFeatures {
class GUIAchievementInfo;
}
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
};
}

namespace SmartData {
class PointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class IAttribute {
public:
    virtual ~IAttribute() {}
};

template <class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x00621F60
template <>
SmartData::Attribute<GUI::GUICommunityFeatures::GUIAchievementInfo*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::~Attribute()
{
}
