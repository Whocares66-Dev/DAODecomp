namespace std { class wstring { public: wstring(const wchar_t*); ~wstring(); const wchar_t* Data() const { const wchar_t* p=ptr; if(capacity<8) p=(const wchar_t*)&ptr; return p; } int unk0; const wchar_t* ptr; int pad[3]; unsigned size, capacity; }; }
namespace ECBase { template<class K,class V,class P> class ECHashMap; template<class K> class ECHashParams; }
namespace Messages {
class MessageReceiver { public: virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4; };
class Observer { public: virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer(); int observed[4]; };
class MessageObserver : public MessageReceiver, public Observer { public: virtual void OnNotify(void*); virtual ~MessageObserver(); };
class Observable { public: virtual ~Observable(); int pad[13]; };
}
namespace SmartData {
class NoMemberLookup; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
class IAttribute { public: virtual void FindMember(); virtual void vf04(); virtual void HasMember(unsigned); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); virtual void GetMemberId(unsigned); virtual void GetMemberName(); virtual void vf20(); virtual void vf24(); virtual void SetFromText(void*); virtual void vf2C(); virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void CreateMemberIterator(); virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void Set(float); };
template<class T,class L,class S,class N> class Attribute : public IAttribute, public Messages::Observable { public: virtual void FindMember(); virtual void GetMemberName(); virtual void AddMember(unsigned,void*); virtual void RemoveMember(unsigned); virtual unsigned char SetMemberName(void*,unsigned); virtual void SetFromText(void*); virtual void CreateMemberIterator(); virtual void Set(float); };
template<> class Attribute<float,NoMemberLookup,InternalStorage,ObserverNotification> : public IAttribute { public: Attribute(const float&); ~Attribute(); int pad[19]; };
typedef Attribute<ECBase::ECHashMap<unsigned, IAttribute*, ECBase::ECHashParams<unsigned> >,NamedMemberLookup,InternalStorage,ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: SmartObject(); virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
unsigned __cdecl Crc32Wide(const wchar_t*,int);
class PortraitProperties : public SmartData::SmartObject { public: PortraitProperties(); virtual ~PortraitProperties(); float unk58,unk5C,unk60,unk64,unk68; SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> field_6C; };
// FUNCTION: 0x006A9F10
PortraitProperties::PortraitProperties() : field_6C(0.0f) {
    SmartData::ObjectAttribute* base = static_cast<SmartData::ObjectAttribute*>(this);
    { std::wstring tag(L"PortraitTint"); unsigned h=Crc32Wide(tag.Data(),tag.size); base->AddMember(h,&field_6C); base->SetMemberName(&tag,h); }
    unk58=0.0f; unk5C=0.0f; unk60=0.6f; unk64=0.0f; unk68=0.0f; field_6C.Set(0.0f); *(float*)((char*)&field_6C+0x10)=0.0f;
}
