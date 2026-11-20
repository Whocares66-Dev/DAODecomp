namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute; class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template <class T, class L = NoMemberLookup, class S = InternalStorage, class N = ObserverNotification> class Attribute {
public:
    Attribute(const Attribute& other);
    int unk[4];
};
template <> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {
public:
    virtual void FindMember();
};
}
namespace GUI {
class BaseA { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); int a; };
class BaseB { public: virtual void OnNotify(void* attribute); int b[4]; };
class BaseD { public: virtual void fd(); int d[0x1f + 8]; };
class GUIScene : public BaseA, public BaseB, public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> >,SmartData::NamedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotify(void* attribute);
};
class GUIBookback : public GUI::GUIScene {
public:
    GUIBookback(const GUIBookback& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    SmartData::Attribute<bool> attr0C0;
    SmartData::Attribute<bool> attr0D0;
};
}
// FUNCTION: 0x00717240
GUI::GUIBookback::GUIBookback(const GUIBookback& other)
    : GUI::GUIScene(other), attr0C0(other.attr0C0), attr0D0(other.attr0D0)
{
}
