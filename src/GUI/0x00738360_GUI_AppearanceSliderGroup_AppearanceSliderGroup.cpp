#include "Messages/MessageReceiver.h"
// Keep the MessageObserver header's dependency variants distinct from the
// independently verified MessageReceiver and Observer declarations.
#include <vector>
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
// The original vtable uses concrete IAttribute defaults for these two slots.
// Preserve their header signatures and ownership while consuming the header's
// pure specifiers as static constants, which occupy no object storage.
#define HasMember(argument) HasMember(argument); static const int HasMemberPureSpecifier
#define GetMemberId(argument) GetMemberId(argument); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These headers carry their own legacy vector declarations.
#define std ObserverStandard
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std
#define std ObservableStandard
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
class TlkString;
namespace SmartData {
class NamedMemberLookup; class NoMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class U,class V,class W> class Attribute { public: ~Attribute(); int unk0[13]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int token);

virtual void AddMember(unsigned int key, void* value);
virtual void RemoveMember(unsigned int key);
virtual unsigned char SetMemberName(void* name, unsigned int key);

virtual void* GetMemberName(unsigned int key);
virtual void vf20();
virtual void NotifyObservers();
virtual void SetFromText(void* text);
virtual void* GetTextInto(void* outText);
virtual void* GetText(void* out);
virtual double GetNumber();
virtual int* GetTypeTag();
virtual bool SetFromAttribute(void* other);
virtual void* CreateMemberIterator();
int unkC[12]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject { public: virtual ~AppearanceSliderGroup(); SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk58; SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk8C; };
}
// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup() {}


