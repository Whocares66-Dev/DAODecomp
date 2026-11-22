extern "C" void __cdecl _invalid_parameter_noinfo();
#include "Messages/Observer.h"
namespace std {
class wstring { public: wstring(const wchar_t*); ~wstring(); int pad; union { wchar_t* ptr; wchar_t buf[8]; }; unsigned size, cap; };
}
namespace ECBase { template<class T> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NamedMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };
class IAttribute { public: virtual void* FindMember(); virtual ~IAttribute(); virtual void HasMember(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*,unsigned int); };
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification { public: virtual void* FindMember(); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(); virtual unsigned char SetMemberName(void*,unsigned int); };


class SmartObject;
class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned int,SmartObject*); int pad; IAttribute inner4; };
}
namespace Messages { class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int a; }; class MessageObserver : public MessageReceiver, public Observer {}; }
namespace SmartData { class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {}; }
namespace GUI { class TournamentScoreboardEntry { public: TournamentScoreboardEntry(); char pad[0xa0]; }; }
namespace std { template<> struct vector<GUI::TournamentScoreboardEntry*> { int unk0; GUI::TournamentScoreboardEntry** begin; GUI::TournamentScoreboardEntry** end; GUI::TournamentScoreboardEntry** cap; struct iterator { vector* owner; GUI::TournamentScoreboardEntry** ptr; iterator(vector* o, GUI::TournamentScoreboardEntry** p):owner(o),ptr(p) {} }; iterator insert(iterator, GUI::TournamentScoreboardEntry* const&); explicit vector(unsigned); ~vector() { ((vector<void*>*)this)->_Tidy(); } }; }
namespace ECBase { template<> class ECDynArray<GUI::TournamentScoreboardEntry*> : public std::vector<GUI::TournamentScoreboardEntry*> { public: void ReserveIfAboveSize(unsigned);  // By-value entry lets the allocation and insertion share the pointer temporary.
    __forceinline void push_back(GUI::TournamentScoreboardEntry* entry) {
        ECDynArray* entries = this;
        unsigned size;
        if (!entries->begin)
            size = 0;
        else
            size = entries->end - entries->begin;
        if (entries->begin) {
            unsigned capacity = entries->cap - entries->begin;
            if (size < capacity) {
                GUI::TournamentScoreboardEntry** end = entries->end;
                *end = entry;
                entries->end = end + 1;
            } else {
                goto insert_entry;
            }
        } else {
insert_entry:
            GUI::TournamentScoreboardEntry** where = entries->end;
            if (entries->begin > where)
                _invalid_parameter_noinfo();
            entries->insert(iterator(entries, where), entry);
        }
    }
 }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::vector<GUI::TournamentScoreboardEntry*>&); ~Attribute(); ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* GetAddress_0xC(); int pad[7]; }; }
class Stub { public: void* GetAddress_0xC(); };
unsigned int Crc32Wide(void*,int);

__forceinline const std::wstring* strptr(const std::wstring& s) { return &s; }
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const std::wstring*,const std::wstring*,int,unsigned,unsigned); virtual ~GUIScene(); virtual void OnNotify(void*); char pad[0x68]; };
class GUITournamentScoreboard : public GUIScene { public: GUITournamentScoreboard(); virtual ~GUITournamentScoreboard(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void RegisterClass(); virtual void RegisterMessageHandlers(); SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUITournamentScoreboard_data; };
}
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
        unsigned key = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        tm->SetObject(key, this);
        tm->inner4.SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Entries");
        unsigned key = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        attr->AddMember(key, &GUITournamentScoreboard_data);
        attr->SetMemberName(&s, key);
    }
}
