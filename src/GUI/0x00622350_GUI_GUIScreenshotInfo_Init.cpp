namespace std { class wstring { public: wstring(const wchar_t*); ~wstring(); int pad; union { wchar_t* ptr; int buf[4]; } storage; unsigned size; unsigned capacity; }; }
unsigned int Crc32Wide(void*, int);
namespace ECBase { class ECString { public: char pad[0x1c]; }; }
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute { public:
 virtual void FindMember(); virtual ~IAttribute(); virtual void HasMember(); virtual void AddMember(unsigned, IAttribute*); virtual void RemoveMember(); virtual void SetMemberName(std::wstring*, unsigned);
 virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
};
template<class T, class L, class S, class N> class Attribute : public IAttribute { public: virtual void SetValue(T); char pad[12]; };
template<class L, class S, class N> class Attribute<ECBase::ECString,L,S,N> : public IAttribute { public: virtual void SetValue(const ECBase::ECString&); char pad[0x24]; };
class SmartObject { public: char pad[0x1c]; IAttribute attr; char pad2[0x38]; };
}
typedef SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> StrAttr;
typedef SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> BoolAttr;
typedef SmartData::Attribute<float,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> FloatAttr;
namespace GUI { class GUIScreenshotInfo : public SmartData::SmartObject { public:
 StrAttr a58,a80,aa8,ad0,af8,a120,a148,a170; FloatAttr a198; BoolAttr a1a8,a1b8,a1c8,a1d8; int unk1e8; bool loaded;
 void Init(const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,const ECBase::ECString*,bool,bool,bool,bool);
}; }
#define REGISTER(name, field) { std::wstring str(L##name); unsigned key = Crc32Wide(str.capacity >= 8 ? str.storage.ptr : (wchar_t*)str.storage.buf, str.size); owner->AddMember(key, &field); owner->SetMemberName(&str, key); }
// FUNCTION: 0x00622350
void GUI::GUIScreenshotInfo::Init(const ECBase::ECString* a,const ECBase::ECString* b,const ECBase::ECString* c,const ECBase::ECString* d,const ECBase::ECString* e,const ECBase::ECString* f,const ECBase::ECString* g,const ECBase::ECString* h,bool i,bool j,bool k,bool l) {
 SmartData::IAttribute* owner;
 { std::wstring str(L"Filename"); owner = &attr; unsigned key = Crc32Wide(str.capacity >= 8 ? str.storage.ptr : (wchar_t*)str.storage.buf, str.size); owner->AddMember(key, &a58); owner->SetMemberName(&str, key); }
 REGISTER("Title",a80); REGISTER("Description",aa8); REGISTER("Date",ad0); REGISTER("Hero",af8); REGISTER("HeroClassID",a120); REGISTER("Status",a148); REGISTER("Type",a170); REGISTER("Online",a1a8); REGISTER("Selected",a1b8); REGISTER("Display",a1c8); REGISTER("InfoChanged",a1d8); REGISTER("Aspect",a198);
 a58.SetValue(*a); a80.SetValue(*b); aa8.SetValue(*c); ad0.SetValue(*d); af8.SetValue(*e); a120.SetValue(*f); a148.SetValue(*g); a170.SetValue(*h); a1a8.SetValue(i); a1b8.SetValue(j); a1c8.SetValue(k); a1d8.SetValue(l); a198.SetValue(0.0f); loaded=false; unk1e8=0;
}
