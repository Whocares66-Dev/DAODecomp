// Candidate for 0x006EBD60 JournalEntry::JournalEntry.
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "JournalEntry.h"
#include "ECBase/ECString.h"
#include "LocString.h"
#include "Stub.h"
#include "ECBase/ECHashParams.h"
#include "ECBase/ECHashMap.h"
#include "SmartData/ObserverNotification.h"




namespace ECBase {



class TlkString { public: int pad[13]; };
}

unsigned int Crc32Wide(void* data, int length);











#include "Messages/IObservable.h"
class TlkString;
namespace SmartData {

template<class T> struct AttributeSize { enum { value = 0x28 }; };
template<> struct AttributeSize<TlkString> { enum { value = 0x34 }; };
template<> struct AttributeSize<bool> { enum { value = 0x10 }; };
template<class K, class V, class P> struct AttributeSize<ECBase::ECHashMap<K,V,P> > { enum { value = 0x3c }; };
template<class T> struct AttributeValue { typedef ECBase::ECString type; };
template<> struct AttributeValue<TlkString> { typedef LocString type; };
template<> struct AttributeValue<bool> { typedef bool type; };
}


// The original hashes each member name through a reference to the caller's temporary: an inline helper
// called with a literal (AGENTS.md string rules; a named local would get a /GS buffer cookie).
static __forceinline void RegisterNamedMember(JournalEntry* self, const ECBase::ECString& name, void* attr)
{
    unsigned int h = Crc32Wide((void*)name.c_str(), name.size());
    self->AddMember(h, attr);
    self->SetMemberName((ECBase::ECString*)&name, h);
}

// FUNCTION: 0x006EBD60
JournalEntry::JournalEntry()
    : resRef(ECBase::ECString()),
      unk80(LocString()),
      description(LocString()),
      parentPlot(ECBase::ECString()),
      areaTag(ECBase::ECString()),
      completed(false),
      name(L""),
      updated(false),
      offerId(ECBase::ECString())
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup>* self = this;
    unsigned int key;
    RegisterNamedMember(this, L"ResRef", &resRef);
    RegisterNamedMember(this, L"Name", &this->unk80);
    RegisterNamedMember(this, L"Description", &description);
    RegisterNamedMember(this, L"ParentPlot", &parentPlot);
    RegisterNamedMember(this, L"AreaTag", &areaTag);
    RegisterNamedMember(this, L"Completed", &completed);
    RegisterNamedMember(this, L"PlotGroup", &name);
    RegisterNamedMember(this, L"Updated", &updated);
    RegisterNamedMember(this, L"OfferId", &offerId);
}
