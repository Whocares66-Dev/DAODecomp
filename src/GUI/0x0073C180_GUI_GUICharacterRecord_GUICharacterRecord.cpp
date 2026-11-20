namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
class IAttribute;
struct NamedMemberLookup {};
template <class T, class L, class S, class N>
class Attribute {
public:
    Attribute(void* other);
    char pad[0x10];
};
}

namespace ECBase {
template <class T> struct ECHashParams {};
template <class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
template <>
class Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual void FindMember();
    virtual void slot0();
};
}

namespace GUI {

class B0 { public: virtual void GetClassInfo(); int pad4; };
class B8 { public: virtual void OnNotify(); virtual void f8b(); char pad[0x10]; };
class B20 { public: virtual void f20(); int pad[0x9c / 4]; };

typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> B1c;

class GUIScene : public B0, public B8, public B1c, public B20 {
public:
    GUIScene(void* src);
    virtual void OnNotify();
};

class GUICharacterRecord : public GUIScene {
public:
    GUICharacterRecord(void* src);
    virtual void GetClassInfo();
    virtual void f8b();
    virtual void slot0();
    virtual void f20();
    void* unkC0;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

}

// FUNCTION: 0x0073C180
GUI::GUICharacterRecord::GUICharacterRecord(void* src)
    : GUIScene(src), unkC0(((GUICharacterRecord*)src)->unkC0), attr(&((GUICharacterRecord*)src)->attr)
{
}
