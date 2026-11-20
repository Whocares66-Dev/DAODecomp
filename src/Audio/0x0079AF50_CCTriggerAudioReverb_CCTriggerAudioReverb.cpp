namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class A, class B, class C, class D> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
    unsigned int Get();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributeType;
}

class Attr38 {
public:
    virtual ~Attr38();
    int pad[0xD];
};



namespace Core {
template<class T>
struct ListBase {
    void ListRemoveValue(const T* value);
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
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

class CGameObject {
public:
    virtual ~CGameObject();
    int pad[5];
};

class SEffectsHolderBase {
public:
    virtual ~SEffectsHolderBase();
    int pad[0x3D0 / 4 - 1];
};

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartData::AttributeType, public Attr38 {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolderBase {
public:
    virtual ~CCObject();
    int GetArea();
};

class CCTrigger : public CCObject {
public:
    virtual ~CCTrigger();
    int pad0[(0x510 - sizeof(CCObject)) / 4];
};

class CCTriggerAudioReverb : public CCTrigger {
public:
    std::wstring reverbString;
    int pad[(0x530 - 0x510 - sizeof(std::wstring)) / 4];
    virtual ~CCTriggerAudioReverb();
};

// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    int area = this->GetArea();
    if (area != 0) {
        unsigned int v = ((SmartData::AttributeType*)((char*)this + 4))->Get();
        ((Core::ListBase<unsigned int>*)((char*)area + 0x12c))->ListRemoveValue(&v);
    }
}

