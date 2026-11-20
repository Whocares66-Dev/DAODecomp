namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Messages {
class MessageReceiver {
public:
 virtual void* GetClassInfo(); virtual void* Clone() = 0; virtual void* RegisterClass();
 virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4;
};
class Observer {
public:
 virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); void* observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~MessageObserver();
};
}
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute(); };
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable {
public: virtual void FindMember(); virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute {
public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
 virtual void OnShow(); virtual void Close(); virtual void Hide();
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*);
 int pad[(0xc0 - 0x24) / 4];
};
class GUIConversation : public GUIScene {
public:
 GUIConversation();
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIConversation();
 virtual void OnShow();
};
}

// FUNCTION: 0x007336E0
GUI::GUIConversation::GUIConversation()
    : GUIScene(L"Conversation", L"conversation", 5, 0, 0)
{
}
