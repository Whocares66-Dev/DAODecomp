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
namespace OnlineFeatures { class Achievement { public: char pad[0x3c]; int id; int unk40; int points; ECBase::ECString title,description,requires,how; char padB8[0x1c]; ECBase::ECString date,icon; bool unlocked,secret,online,isNew; }; }
namespace GUI { namespace GUICommunityFeatures { class GUIAchievementInfo : public SmartData::SmartObject { public:
 void Init(OnlineFeatures::Achievement*);
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m58,m68;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m78,mA0,mC8,mF0,m118,m140;
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m168,m178,m188,m198;
}; } }
#define REGISTER(name, field) { std::wstring str(L##name); unsigned key = Crc32Wide(str.capacity >= 8 ? str.storage.ptr : (wchar_t*)str.storage.buf, str.size); owner->AddMember(key, &field); owner->SetMemberName(&str, key); }
// FUNCTION: 0x00622A00
void GUI::GUICommunityFeatures::GUIAchievementInfo::Init(OnlineFeatures::Achievement* a) {
 SmartData::IAttribute* owner;
 { std::wstring str(L"ID"); owner = &attr; unsigned key = Crc32Wide(str.capacity >= 8 ? str.storage.ptr : (wchar_t*)str.storage.buf, str.size); owner->AddMember(key, &m58); owner->SetMemberName(&str, key); } REGISTER("Points",m68); REGISTER("Title",m78); REGISTER("Description",mA0); REGISTER("Requires",mC8); REGISTER("HowToUnlock",mF0); REGISTER("Icon",m118); REGISTER("UnlockedDate",m140); REGISTER("Unlocked",m168); REGISTER("Online",m178); REGISTER("New",m188); REGISTER("Secret",m198);
 m58.SetValue(a->id); m68.SetValue(a->points); m78.SetValue(a->title); mA0.SetValue(a->description); mC8.SetValue(a->requires); mF0.SetValue(a->how); m118.SetValue(a->icon); m140.SetValue(a->date); m168.SetValue(a->unlocked); m178.SetValue(a->online); m188.SetValue(a->isNew); m198.SetValue(a->secret);
}




