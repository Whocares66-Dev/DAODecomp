// Candidate for 0x0079ADD0 CCTrigger::~CCTrigger.

class AIMaster {
public:
    int ClearAILevel(void* object);
};

class CCModule {
public:
    void RemoveNamedSlot(void* a, void* b);
};

class CClientExoApp {
public:
    char pad0[0x1ac];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

void operator_delete(void* p);

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct Vector4f {
    float v[4];
};

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> class ECHashMap;
}
namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void*) = 0;
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void*);
};
}
namespace SmartData {
class IAttribute;
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
    void* Get();
};
class AttrBase2 { public: virtual ~AttrBase2(); int unk4[13]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrBase2 {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}
class CGameObject {
public:
    virtual ~CGameObject();
    SmartData::Attribute<int, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
    int attrPad[3];
    int unk14;
};
class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
};
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual ~CCObject();
    int pad0[(0xb8 - 0x74) / 4];
    int namedSlotB8;
    int pad1[(0x440 - 0xbc) / 4];
    void ReleaseAnimation();
    int GetArea();
};

class CCTrigger : public CCObject {
public:
    virtual ~CCTrigger();
    std::wstring linkedTo;
    int pad2;
    std::wstring keyName;
    int pad3[(0x490 - 0x47c) / 4];
    Vector4f* points;
    int pad4;
    unsigned int* outlineIndices;
    int pad5[(0x4b0 - 0x49c) / 4];
    std::vector<void*> vec;
    void RemoveFromArea();
};

// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        m->RemoveNamedSlot(&this->namedSlotB8, attr.Get());
    }
    if (this->GetArea() != 0) {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
    if (this->points != 0) {
        operator_delete(this->points);
        this->points = 0;
    }
    if (this->outlineIndices != 0) {
        operator_delete(this->outlineIndices);
        this->outlineIndices = 0;
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
}
