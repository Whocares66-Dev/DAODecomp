#pragma inline_depth(255)
#include "ECBase/ECString.h"
#include "SmartData/IAttribute.h"
#include "SmartData/ObserverNotification.h"
namespace SmartData {
class NoMemberLookup {}; class InternalStorage {}; 
class ConcreteAttribute : public IAttribute { public:
 virtual void* FindMember(unsigned);
 virtual int HasMember(unsigned);
 virtual void AddMember(unsigned, void*);
 virtual void RemoveMember(unsigned);
 virtual unsigned char SetMemberName(void*, unsigned);
 virtual unsigned GetMemberId(void*);
 virtual void* GetMemberName(unsigned);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
};
template<class T, class L, class S, class N> class Attribute : public ConcreteAttribute { public: virtual void SetValue(T); char pad[12]; };
template<class L, class S, class N> class Attribute<ECBase::ECString,L,S,N> : public ConcreteAttribute { public: virtual void SetValue(const ECBase::ECString&); char pad[0x24]; };
class SmartObject { public: char pad[0x1c]; ConcreteAttribute attr; char pad2[0x38]; };
}
namespace OnlineFeatures { class Achievement { public: char pad[0x3c]; int id; int unk40; int points; ECBase::ECString title,description,requires,how; char padB8[0x1c]; ECBase::ECString date,icon; bool unlocked,secret,online,isNew; }; }
namespace GUI { namespace GUICommunityFeatures { class GUIAchievementInfo : public SmartData::SmartObject { public:
 void Init(OnlineFeatures::Achievement*);
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m58,m68;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m78,mA0,mC8,mF0,m118,m140;
 SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> m168,m178,m188,m198;
}; } }
class RegistrationName {
 // Word-aligned storage keeps VC8's extra GS buffer cookie out of Init;
 // the object constructed here is a real ECString with its normal lifetime.
 unsigned storage[sizeof(ECBase::ECString) / sizeof(unsigned)];
 RegistrationName(const RegistrationName&);
 RegistrationName& operator=(const RegistrationName&);
public:
 // VC8's explicit constructor syntax also avoids placement-new cleanup states.
 __forceinline RegistrationName(const wchar_t* text) { get().ECString::ECString(text); }
 __forceinline ~RegistrationName() { get().~ECString(); }
 __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
};
#define REGISTER(name, field) { RegistrationName str(L##name); unsigned key = Crc32Wide(const_cast<wchar_t*>(str.get().c_str()), str.get().size()); owner->AddMember(key, &field); owner->SetMemberName(&str.get(), key); }
// FUNCTION: 0x00622A00
void GUI::GUICommunityFeatures::GUIAchievementInfo::Init(OnlineFeatures::Achievement* a) {
 SmartData::IAttribute* owner;
 { RegistrationName str(L"ID"); owner = &attr; unsigned key = Crc32Wide(const_cast<wchar_t*>(str.get().c_str()), str.get().size()); owner->AddMember(key, &m58); owner->SetMemberName(&str.get(), key); } REGISTER("Points",m68); REGISTER("Title",m78); REGISTER("Description",mA0); REGISTER("Requires",mC8); REGISTER("HowToUnlock",mF0); REGISTER("Icon",m118); REGISTER("UnlockedDate",m140); REGISTER("Unlocked",m168); REGISTER("Online",m178); REGISTER("New",m188); REGISTER("Secret",m198);
 m58.SetValue(a->id); m68.SetValue(a->points); m78.SetValue(a->title); mA0.SetValue(a->description); mC8.SetValue(a->requires); mF0.SetValue(a->how); m118.SetValue(a->icon); m140.SetValue(a->date); m168.SetValue(a->unlocked); m178.SetValue(a->online); m188.SetValue(a->isNew); m198.SetValue(a->secret);
}
