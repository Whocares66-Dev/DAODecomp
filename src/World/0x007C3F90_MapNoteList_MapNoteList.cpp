// These inherited slots have concrete out-of-line implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"
#include <string>
// The standalone headers recover alternative versions of the embedded bases.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}

// The game uses out-of-line instantiations of these standard containers.
namespace std {
template<> class vector<void*, allocator<void*> > {
public:
    int unk00[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > : public _String_val<wchar_t, allocator<wchar_t> > {
public:
    union { wchar_t buffer[8]; wchar_t* heap; };
    unsigned int _Mysize;
    unsigned int _Myres;
    basic_string(const wchar_t* s);
    ~basic_string();
    const wchar_t* c_str() const { return _Myres >= 8 ? heap : buffer; }
    unsigned int size() const { return _Mysize; }
};
}

namespace ECBase {
template<class K> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template<class T> class ECDynArray;
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T> class IndexedPointerMemberLookup {};
class AttrB { public: virtual ~AttrB(); char pad[0x38 - 4]; };
template<class A, class B, class C, class D> class Attribute {
public:
    Attribute(const std::vector<void*>& array);
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    ECBase::ECDynArray<unsigned int>* GetAddress_0xC();
    ~Attribute();
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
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
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttrB {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace SmartData {
class TokenManager {
public:
    int unk0;
    Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> unk4;
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
};
}

class MapNoteList : public SmartData::SmartObject {
public:
    MapNoteList();
    virtual ~MapNoteList();
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, int, int, int> mapNotes;
    char padTail[0x74 - 0x5c];
    static MapNoteList* s_instance;
    static void* GetMapNotes();
};

// FUNCTION: 0x007C3F90
MapNoteList::MapNoteList() : mapNotes(std::vector<void*>(0))
{
    {
        std::wstring name(L"MapNotes");
        void* data; data = const_cast<wchar_t*>(name.c_str());
        unsigned int key = Crc32Wide(data, name.size());
        SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* a = this;
        a->AddMember(key, &mapNotes);
        a->SetMemberName(&name, key);
    }
    {
        unsigned int key2;
        std::wstring name2(L"MapNoteList");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        key2 = Crc32Wide(const_cast<wchar_t*>(name2.c_str()), name2.size());
        tm->SetObject(key2, this);
        tm->unk4.SetMemberName(&name2, key2);
    }
}
