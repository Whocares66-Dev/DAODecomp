#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Stub.h"
#include "CResRef.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/Message.h"
#include "ECBase/ECString.h"

#include "Messages/IObservable.h"




namespace ECBase {  template<class T> struct ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }

namespace ItemTemplate {
void ReadDisplay(CResRef*,void*,void*,ECBase::ECString*,void*);
}
unsigned int __cdecl Crc32Wide(const void*,int);
namespace GUI { class Ingredient : public SmartData::SmartObject { public:
 ECBase::ECString name58;
 SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr74,attr9C;
 SmartData::Attribute<int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC4,attrD4;
 ECBase::ECString nameE4;
 Ingredient(const ECBase::ECString&,int); virtual ~Ingredient();
}; }
// A member registered under its name's hash: the name is the caller's temporary (AGENTS.md).
static __forceinline void RegisterNamedMember(SmartData::IAttribute* p, const ECBase::ECString& name, void* attr)
{
    unsigned int id = Crc32Wide(name.c_str(), (int)name.size());
    p->AddMember(id, attr);
    p->SetMemberName((void*)&name, id);
}
#pragma pack(push, 1)
// FUNCTION: 0x00725E70
GUI::Ingredient::Ingredient(const ECBase::ECString& name, int count) : name58(name), attr74((const ECBase::ECString&)ECBase::ECString()), attr9C((const ECBase::ECString&)ECBase::ECString()), attrC4(count), attrD4(0), nameE4() {
 RegisterNamedMember((SmartData::IAttribute*)this, L"Name", &attr74);
 RegisterNamedMember((SmartData::IAttribute*)this, L"Icon", &attr9C);
 RegisterNamedMember((SmartData::IAttribute*)this, L"Need", &attrC4);
 RegisterNamedMember((SmartData::IAttribute*)this, L"Have", &attrD4);
 int out; struct { char pad0[3]; CResRef ref; ECBase::ECString temp; } display; display.ref.CResRef::CResRef(name); ItemTemplate::ReadDisplay(&display.ref, ((Stub*)&attr74)->GetAddress_0xC(), ((Stub*)&attr9C)->GetAddress_0xC(), &display.temp, &out);
}


#pragma pack(pop)
