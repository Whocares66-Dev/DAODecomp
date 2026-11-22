// The standalone receiver header and observer header carry incompatible receiver declarations.
namespace StandaloneReceiverHeader {
#include "Messages/MessageReceiver.h"
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// IAttribute.cpp supplies the inherited implementations used in this vtable.
// Absorb the header's pure specifiers without changing signatures or layout.
#define HasMember(arg) HasMember(arg); static const int hasMemberPureSpecifier
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
extern "C" void __cdecl _invalid_parameter_noinfo();
#include <string>
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t*);
    ~basic_string();
    int pad;
    union { wchar_t* ptr; wchar_t buf[8]; };
    unsigned length, capacity;
    __forceinline const wchar_t* c_str() const { return capacity >= 8 ? ptr : buf; }
    __forceinline unsigned size() const { return length; }
};
}
namespace ECBase { template<class T> class ECDynArray; }
namespace ECBase { template<class T> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NamedMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int);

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
};


class SmartObject;
class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned int,SmartObject*); int pad; unsigned char inner4[4]; };
}
namespace SmartData { class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {}; }
namespace GUI { class TournamentScoreboardEntry { public: TournamentScoreboardEntry(); char pad[0xa0]; }; }
namespace std {
template<> vector<GUI::TournamentScoreboardEntry*>::vector(unsigned int);
template<> void vector<GUI::TournamentScoreboardEntry*>::_Tidy();
template<> inline vector<GUI::TournamentScoreboardEntry*>::~vector() { _Tidy(); }
template<> vector<GUI::TournamentScoreboardEntry*>::iterator vector<GUI::TournamentScoreboardEntry*>::insert(iterator, GUI::TournamentScoreboardEntry* const&);
}
namespace ECBase { template<> class ECDynArray<GUI::TournamentScoreboardEntry*> : public std::vector<GUI::TournamentScoreboardEntry*> { public: void ReserveIfAboveSize(unsigned);  // By-value entry lets the allocation and insertion share the pointer temporary.
    __forceinline void push_back(GUI::TournamentScoreboardEntry* entry) {
        ECDynArray* entries = this;
        unsigned size;
        if (!entries->_Myfirst)
            size = 0;
        else
            size = entries->_Mylast - entries->_Myfirst;
        if (entries->_Myfirst) {
            unsigned capacity = entries->_Myend - entries->_Myfirst;
            if (size < capacity) {
                GUI::TournamentScoreboardEntry** end = entries->_Mylast;
                *end = entry;
                entries->_Mylast = end + 1;
            } else {
                goto insert_entry;
            }
        } else {
insert_entry:
            GUI::TournamentScoreboardEntry** where = entries->_Mylast;
            entries->insert(iterator(where, entries), entry);
        }
    }
 }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::vector<GUI::TournamentScoreboardEntry*>&); ~Attribute(); ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* GetAddress_0xC(); int pad[7]; }; }
unsigned int Crc32Wide(void*,int);

__forceinline const std::wstring* strptr(const std::wstring& s) { return &s; }
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const std::wstring*,const std::wstring*,int,unsigned,unsigned); virtual ~GUIScene(); virtual void OnNotify(void*); char pad[0x68]; };
class GUITournamentScoreboard : public GUIScene { public: GUITournamentScoreboard(); virtual ~GUITournamentScoreboard(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUITournamentScoreboard_data; };
}
#pragma strict_gs_check(off)
// FUNCTION: 0x0072BCD0
GUI::GUITournamentScoreboard::GUITournamentScoreboard() : GUIScene(strptr(L"TournamentScoreboard"),strptr(L"TournamentScoreboard"),5,0,0), GUITournamentScoreboard_data(std::vector<TournamentScoreboardEntry*>(0)) {
    SmartData::IAttribute* attr=this;
    ECBase::ECDynArray<TournamentScoreboardEntry*>* entries = (ECBase::ECDynArray<TournamentScoreboardEntry*>*)((Stub*)&GUITournamentScoreboard_data)->GetAddress_0xC();
    entries->ReserveIfAboveSize(15);
    for (int i=15; i; --i) {
        entries->push_back(new TournamentScoreboardEntry);
    }
    {
        std::wstring s(L"TournamentScoreboard");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = Crc32Wide((void*)s.c_str(), s.size());
        tm->SetObject(key, this);
        ((SmartData::IAttribute*)tm->inner4)->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Entries");
        unsigned key = Crc32Wide((void*)s.c_str(), s.size());
        attr->AddMember(key, &GUITournamentScoreboard_data);
        attr->SetMemberName(&s, key);
    }
}
