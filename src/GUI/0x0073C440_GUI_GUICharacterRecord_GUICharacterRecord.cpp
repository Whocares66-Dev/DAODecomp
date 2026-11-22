// Candidate for 0x0073C440 GUI::GUICharacterRecord::GUICharacterRecord.
#include <xstring>
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t* text);
    basic_string(const char* text);
    ~basic_string();
    int u0;
    wchar_t* ptr;
    int u8;
    int uC;
    int u10;
    unsigned int length;
    unsigned int capacity;
    const wchar_t* Data() const { const wchar_t* p = ptr; if (capacity < 8) p = (const wchar_t*)(&ptr); return p; }
};
}


#include "Messages/MessageObserver.h"
// The named attribute inherits the concrete base implementations of these slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These standalone headers carry incompatible embedded dependency views.
namespace StandaloneMessageHeaders {
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class TokenObj {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Notify(void* name, unsigned int key);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    char pad0[4];
    TokenObj obj;
};

class NamedMemberLookup {}; class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
    virtual void* CreateMemberIterator();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
template<> class Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const float& v);
    ~Attribute();
    char pad[0x10];
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> NamedAttribute;

class SmartObject : public Messages::MessageObserver, public NamedAttribute {
};
}

namespace GUI {
class GUIPaperdoll;
class GUIScene : public SmartData::SmartObject {
public:
    virtual void OnNotify(void*);
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    char pad0[0xc0 - 0x28];
};

class GUICharacterRecord : public GUIScene {
public:
    GUICharacterRecord();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUICharacterRecord();
    virtual void OnShow();
    virtual void Close();
    GUIPaperdoll* paperdoll;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

// FUNCTION: 0x0073C440
GUI::GUICharacterRecord::GUICharacterRecord()
    : GUIScene(L"CharacterRecord", L"CharacterRecord", 3, 10, 0),
      paperdoll(0), attr(0.0f)
{
    {
        const std::wstring& n = std::wstring("GUICharacterRecord");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int crc = Crc32Wide(n.Data(), n.length);
        tm->SetObject(crc, this);
        tm->obj.Notify((void*)&n, crc);
    }
    {
        std::wstring g("GameCompletionPercentage");
        unsigned int crc2 = Crc32Wide(g.Data(), g.length);
        static_cast<SmartData::NamedAttribute*>(this)->AddMember(crc2, &attr);
        static_cast<SmartData::NamedAttribute*>(this)->SetMemberName(&g, crc2);
    }
}

