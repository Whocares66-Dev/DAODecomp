namespace ECBase {
class ECString { public: int unk0; };
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace Messages {
class MessageReceiver {
public:
 virtual void GetClassInfo(); virtual void Clone(); virtual void RegisterClass();
 virtual void RegisterMessageHandlers(); virtual ~MessageReceiver() {} int unk4;
};
class Observer {
public:
 virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer() {} int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer { public: virtual ~MessageObserver() {} };
class Observable { public: virtual ~Observable(); int unk4; };
}
namespace SmartData {
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
template<class T, class L, class S, class N> class Attribute {
public: Attribute(const Attribute&); ~Attribute();
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute();
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual void OnNotify(void*); virtual ~GUIScene(); int pad[(0xC0 - 0x28) / 4];
};
class GUIStartMenu : public GUIScene {
public:
 GUIStartMenu(const GUIStartMenu&); virtual void GetClassInfo(); virtual void Clone();
 virtual void RegisterClass(); virtual ~GUIStartMenu(); virtual void Close();
 SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> data;
};
}
// FUNCTION: 0x0072E800
GUI::GUIStartMenu::GUIStartMenu(const GUIStartMenu& other) : GUIScene(other), data(other.data) {}
