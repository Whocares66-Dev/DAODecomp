#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#define MessageReceiver MessageObserverReceiver
#define wstring HeaderWstring
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#undef MessageReceiver
// These slots use the inherited concrete implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureMarker
#define GetMemberId(name) GetMemberId(name); static const int memberIdPureMarker
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember  // verified class header (tools/adopt.py)
#undef wstring
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { template<class T> class ECDynArray; }
namespace std {
class wstring { public: wstring(const wchar_t*); ~wstring(); int pad; union { wchar_t* ptr; wchar_t buf[8]; }; unsigned size, cap; };
}
namespace ECBase { template<class T> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NamedMemberLookup {}; struct IndexedPointerMemberLookup {}; struct InternalStorage {}; struct ObserverNotification { virtual ~ObserverNotification(); int pad[13]; };
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public ObserverNotification { public: virtual void* FindMember(unsigned int); virtual ~Attribute(); virtual void AddMember(unsigned int,void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*,unsigned int); virtual void* GetMemberName(unsigned int); virtual void vf20(); virtual void NotifyObservers(); virtual void SetFromText(void*); virtual void* GetTextInto(void*); virtual void* GetText(void*); virtual double GetNumber(); virtual int* GetTypeTag(); virtual bool SetFromAttribute(void*); virtual void* CreateMemberIterator(); };


class SmartObject;
class TokenManager { public: static TokenManager* Get(); void SetObject(unsigned int,SmartObject*); int pad; };
}
namespace SmartData { class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {}; }
namespace GUI { class ChampionshipScoreboardEntry { public: ChampionshipScoreboardEntry(); char pad[0xa0]; }; }
namespace std { template<> class vector<void*> { public: void _Tidy() throw(); }; }
namespace std { template<> struct vector<GUI::ChampionshipScoreboardEntry*> { int unk0; GUI::ChampionshipScoreboardEntry** begin; GUI::ChampionshipScoreboardEntry** end; GUI::ChampionshipScoreboardEntry** cap; struct iterator { vector* owner; GUI::ChampionshipScoreboardEntry** ptr; iterator(vector* o, GUI::ChampionshipScoreboardEntry** p):owner(o),ptr(p) {} }; iterator insert(iterator, GUI::ChampionshipScoreboardEntry* const&); explicit vector(unsigned); ~vector() { ((vector<void*>*)this)->_Tidy(); } }; }
namespace ECBase { template<> class ECDynArray<GUI::ChampionshipScoreboardEntry*> : public std::vector<GUI::ChampionshipScoreboardEntry*> { public: void ReserveIfAboveSize(unsigned);  // By-value entry lets the allocation and insertion share the pointer temporary.
    __forceinline void push_back(GUI::ChampionshipScoreboardEntry* entry) {
        ECDynArray* entries = this;
        unsigned size;
        if (!entries->begin)
            size = 0;
        else
            size = entries->end - entries->begin;
        if (entries->begin) {
            unsigned capacity = entries->cap - entries->begin;
            if (size < capacity) {
                GUI::ChampionshipScoreboardEntry** end = entries->end;
                *end = entry;
                entries->end = end + 1;
            } else {
                goto insert_entry;
            }
        } else {
insert_entry:
            GUI::ChampionshipScoreboardEntry** where = entries->end;
            if (entries->begin > where)
                _invalid_parameter_noinfo();
            entries->insert(iterator(entries, where), entry);
        }
    }
 }; }
namespace SmartData { template<> class Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: Attribute(const std::vector<GUI::ChampionshipScoreboardEntry*>&); ~Attribute(); ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>* GetAddress_0xC(); int pad[7]; }; }
unsigned int Crc32Wide(void*,int);

__forceinline const std::wstring* strptr(const std::wstring& s) { return &s; }
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const std::wstring*,const std::wstring*,int,unsigned,unsigned); virtual ~GUIScene(); virtual void OnNotify(void*); char pad[0x68]; };
class GUIChampionshipScoreboard : public GUIScene { public: GUIChampionshipScoreboard(); virtual ~GUIChampionshipScoreboard(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); SmartData::Attribute<ECBase::ECDynArray<ChampionshipScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUIChampionshipScoreboard_data; };
}
// FUNCTION: 0x0072C890
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard() : GUIScene(strptr(L"ChampionshipScoreboard"),strptr(L"ChampionshipScoreboard"),5,0,0), GUIChampionshipScoreboard_data(std::vector<ChampionshipScoreboardEntry*>(0)) {
    SmartData::IAttribute* attr=this;
    ECBase::ECDynArray<ChampionshipScoreboardEntry*>* entries = (ECBase::ECDynArray<ChampionshipScoreboardEntry*>*)((Stub*)&GUIChampionshipScoreboard_data)->GetAddress_0xC();
    entries->ReserveIfAboveSize(31);
    for (int i=31; i; --i) {
        entries->push_back(new ChampionshipScoreboardEntry);
    }
    {
        std::wstring s(L"ChampionshipScoreboard");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        tm->SetObject(key, this);
        ((SmartData::IAttribute*)((char*)tm + 4))->SetMemberName(&s, key);
    }
    {
        std::wstring s(L"Entries");
        unsigned key = Crc32Wide(s.cap >= 8 ? (void*)s.ptr : (void*)s.buf, s.size);
        attr->AddMember(key, &GUIChampionshipScoreboard_data);
        attr->SetMemberName(&s, key);
    }
}
