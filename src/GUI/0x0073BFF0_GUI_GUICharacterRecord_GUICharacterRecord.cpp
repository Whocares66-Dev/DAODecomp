// Candidate for 0x0073BFF0 GUI::GUICharacterRecord::~GUICharacterRecord.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

namespace Messages { class Observable { public: virtual ~Observable(); }; }
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); }; class NamedMemberLookup {};
class TokenLookup {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual unsigned GetToken(std::wstring& name);
};

class TokenManager {
public:
    int unk0;
    TokenLookup data;
    static TokenManager* Get();
    void ClearObject(unsigned hash);
};

class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void FindMember();
    ~Attribute();
};
}

namespace GUI {

class GUIPaperdoll {
public:
    void UnregisterToken();
};

class PendingObject {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(int flags);
};

}
namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void Slot3();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void*);
    virtual void OnNotifierDestroyed(void*);
    virtual ~Observer();
    int pad[4];
};
}
namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void OnNotify(void*);
    char pad[0xc0 - 0x24];
};
class GUICharacterRecord : public GUIScene {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual ~GUICharacterRecord();
    virtual void OnShow();
    virtual void Close();
    GUIPaperdoll* paperdoll;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};

}

// FUNCTION: 0x0073BFF0
GUI::GUICharacterRecord::~GUICharacterRecord()
{
    {
        std::wstring name("GUICharacterRecord");
        SmartData::TokenManager* m = SmartData::TokenManager::Get();
        unsigned h = m->data.GetToken(name);
        m->ClearObject(h);
    }
    if (paperdoll != 0) {
        paperdoll->UnregisterToken();
    }
    PendingObject* p = (PendingObject*)paperdoll;
    if (p != 0) {
        p->Release(1);
    }
}
