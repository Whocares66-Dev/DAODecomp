// Candidate for 0x0060E840 GUI::HighlightInfo::HighlightInfo.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int header;
    union {
        wchar_t* ptr;
        int storage[4];
    };
    unsigned size;
    unsigned capacity;
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
class Observable { public: virtual ~Observable(); virtual void AddObserver(); };
}
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute { public: virtual void FindMember(); virtual ~IAttribute() throw(); virtual void HasMember(); };
class NoMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {};
class ObserverNotification : public Messages::Observable {};
template<class T, class L, class S, class N> class Attribute : public IAttribute, public N { public: Attribute(const T&) throw(); virtual void FindMember(); virtual ~Attribute() throw(); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*, unsigned int); int unk8; T value; };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute { public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2C[11]; };
}
namespace GUI {
class HighlightInfo : public SmartData::SmartObject { public: HighlightInfo(); virtual ~HighlightInfo(); SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool58; SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrInt68; };
}

// FUNCTION: 0x0060E840
GUI::HighlightInfo::HighlightInfo() : attrBool58(false), attrInt68(0) {
    SmartData::SmartAttribute* base = this;
    unsigned int k1;
    unsigned int k2;
    {
        std::wstring s1(L"Highlight");
        void* d1;
        if (s1.capacity >= 8) d1 = s1.ptr; else d1 = &s1.storage;
        k1 = Crc32Wide(d1, s1.size);
        base->AddMember(k1, &attrBool58);
        base->SetMemberName(&s1, k1);
    }
    {
        std::wstring s2(L"HighlightArg");
        void* d2;
        if (s2.capacity >= 8) d2 = s2.ptr; else d2 = &s2.storage;
        k2 = Crc32Wide(d2, s2.size);
        base->AddMember(k2, &attrInt68);
        base->SetMemberName(&s2, k2);
    }
}
