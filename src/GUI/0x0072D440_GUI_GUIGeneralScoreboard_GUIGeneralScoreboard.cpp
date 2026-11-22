// Candidate for 0x0072D440 GUI::GUIGeneralScoreboard::GUIGeneralScoreboard

// The registry inherits the two default implementations defined in IAttribute.cpp.
// Retain their header signatures while allowing this concrete vtable to use them.
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <string>
#include "Messages/MessageObserver.h"

// These standalone headers also declare bases embedded in MessageObserver.h.
namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#define Observer StandaloneObserver
#define Observable ObserverObservable
#define vector ObserverVector
#include "Messages/Observer.h"
#undef vector
#undef Observable
#undef Observer

#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
template<> vector<void*>::vector(size_type);
template<> void vector<void*>::_Tidy() throw();
}

// Keep the original word-aligned storage for the strings on the constructor stack.
struct StringStorage { unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)]; };
inline void* operator new(size_t, StringStorage& storage) throw() { return &storage; }
class LocalName {
    StringStorage storage;
public:
    __forceinline LocalName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline ~LocalName() { value().~basic_string(); }
};

unsigned int Crc32Wide(const wchar_t* data, int length);

namespace ECBase {
template<class T> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}
namespace SmartData {
class SmartObject;
struct IndexedPointerMemberLookup;
struct NamedMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class L, class S, class N> class Attribute;
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >, NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(unsigned int token);
 virtual ~Attribute();
 virtual void AddMember(unsigned key, void* value);
 virtual void RemoveMember(unsigned int key);
 virtual unsigned char SetMemberName(void* name, unsigned key);
 virtual void* CreateMemberIterator();
 virtual void* GetMemberName(unsigned int key);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void* text);
 virtual void* GetTextInto(void* outText);
 virtual void* GetText(void* out);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void* other);
 int storage[0x30/4];
};
typedef Attribute<ECBase::ECHashMap<unsigned,IAttribute*,ECBase::ECHashParams<unsigned> >, NamedMemberLookup,InternalStorage,ObserverNotification> MemberAttribute;
class TokenManager {
public:
 int unk0;
 MemberAttribute registry;
 static TokenManager* Get();
 void SetObject(unsigned key, SmartObject* obj);
};
class SmartObject : public Messages::MessageObserver, public MemberAttribute {
public:
 virtual ~SmartObject();
};
}
namespace GUI { class GeneralScoreboardEntry; }
namespace SmartData {
template<> class Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> {
public:
 Attribute(const std::vector<void*>& array);
 ~Attribute();
 int pad[7];
};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned b, unsigned flags);
 virtual void OnShow();
 virtual void Close();
 virtual void Hide();
 virtual ~GUIScene();
 virtual void OnNotify(void* message);
 int pad0[(0xc0 - 0x58)/4];
};
class GUIGeneralScoreboard : public GUIScene {
public:
 GUIGeneralScoreboard();
 virtual Messages::ClassInfo* GetClassInfo();
 virtual void* Clone();
 virtual void* RegisterClass();
 virtual ~GUIGeneralScoreboard();
 virtual void OnShow();
 virtual void Close();
 SmartData::Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUIGeneralScoreboard_data;
};
}

// FUNCTION: 0x0072D440
GUI::GUIGeneralScoreboard::GUIGeneralScoreboard()
    : GUIScene(LocalName(L"GeneralScoreboard").value(), LocalName(L"GeneralScoreboard").value(), 5, 0, 0)
    , GUIGeneralScoreboard_data(std::vector<void*>(0))
{
    {
        LocalName local(L"GeneralScoreboard");
        std::wstring& name = local.value();
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = Crc32Wide(name.c_str(), name.size());
        tm->SetObject(key, this);
        tm->registry.SetMemberName(&name, key);
    }
    {
        LocalName local(L"Entries");
        std::wstring& entries = local.value();
        unsigned key = Crc32Wide(entries.c_str(), entries.size());
        SmartData::IAttribute* attr = this;
        attr->AddMember(key, &GUIGeneralScoreboard_data);
        attr->SetMemberName(&entries, key);
    }
}

