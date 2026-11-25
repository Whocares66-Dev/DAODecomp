#include "Messages/MessageReceiver.h"
#include <vector>
#include "Messages/MessageObserver.h"
// The original vtable uses concrete IAttribute defaults for these two slots.
// Preserve their header signatures and ownership while consuming the header's
// pure specifiers as static constants, which occupy no object storage.
#define HasMember(argument) HasMember(argument); static const int HasMemberPureSpecifier
#define GetMemberId(argument) GetMemberId(argument); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
// These headers carry their own legacy vector declarations.
#include "Messages/Observer.h"
#include "Messages/Observable.h"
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
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual Messages::MessageObserver* Clone(); virtual int RegisterClass(); virtual ~SmartObject(); };
}
namespace GUI {
class AppearanceSliderGroup : public SmartData::SmartObject { public: virtual ~AppearanceSliderGroup(); SmartData::Attribute<TlkString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk58; SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> unk8C; };
}
// FUNCTION: 0x00738360
GUI::AppearanceSliderGroup::~AppearanceSliderGroup() {}


