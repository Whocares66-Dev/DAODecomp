// Candidate for 0x0073BFF0 GUI::GUICharacterRecord::~GUICharacterRecord.

#include "Messages/MessageReceiver.h"
// These slots use the concrete IAttribute implementations in this binary.
// Absorb the recovered pure specifiers without adding instance storage.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// Isolate the helper declarations embedded in the two observer headers.
#define std ObserverContainers
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std
#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int pad[7];
    basic_string(const char* text);
    ~basic_string();
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {};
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
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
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
namespace GUI {
class GUIScene : public Messages::MessageReceiver, public Messages::Observer, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual ~GUIScene();
    virtual void OnShow();
    virtual void Close();
    virtual void OnNotify(void*);
    char pad[0xc0 - sizeof(Messages::MessageReceiver) - sizeof(Messages::Observer) - sizeof(SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>)];
};
class GUICharacterRecord : public GUIScene {
public:
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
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
