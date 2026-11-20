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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad0;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int pad0[4];
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class N, class S, class O> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute() {}
};

class AttrBase2 {
public:
    virtual ~AttrBase2() {}
};
}

namespace GUI {

class GUIScene : public Messages::MessageReceiver, public Messages::Observer,
                 public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrBase2 {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void OnNotify(void* message);
    virtual void Close();
    virtual void Hide();
    virtual ~GUIScene();
    int pad[0x26];
};

class GUIFloatyLayer : public GUIScene {
public:
    GUIFloatyLayer();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIFloatyLayer();
    virtual void OnShow();
};

}

// FUNCTION: 0x00724FE0
GUI::GUIFloatyLayer::GUIFloatyLayer()
    : GUIScene(L"FloatyLayer", L"FloatyLayer", 0, 0, 0x0)
{
}
