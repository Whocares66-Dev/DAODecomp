#include "Messages/MessageReceiver.h"
// MessageObserver.h supplies its own ClassInfo-typed receiver interface.
#include <vector>
#define MessageReceiver ObserverReceiverInterface
#include "Messages/MessageObserver.h"
#undef MessageReceiver
// This vtable inherits the IAttribute implementations at 00407230 and
// 00406000. Keep the header signatures and slot order, but consume the
// two pure-specifiers as static constants (no instance storage).
#define HasMember(param) HasMember(param); static const bool HasMemberIsPure
#define GetMemberId(param) GetMemberId(param); static const bool GetMemberIdIsPure
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// Keep the headers' private observer and container views distinct from
// the complete message-observer interface and the standard library.
#define std ObserverArrayStorage
#define Observer ArrayObserver
#define Observable ObservedInterface
#include "Messages/Observer.h"
#undef Observable
#undef Observer
#undef std
#define std ObservableArrayStorage
#define Observer NotificationTarget
#include "Messages/Observable.h"
#undef Observer
#undef std
namespace ECBase {
struct unk_ptr;
template<> class ECDynArray<unk_ptr> { public: void DestroyAll(char); };
template<class T> struct ECHashParams;
template<class K, class V, class P> struct ECHashMap;
}
namespace GUI { struct Recipe; }
namespace SmartData {
struct IndexedPointerMemberLookup; struct NoMemberLookup; struct NamedMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T, class Lookup, class Storage, class Notify> class Attribute { public: ~Attribute(); int pad[4]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int);
 virtual ~Attribute();
 virtual void AddMember(unsigned int, void*);
 virtual void RemoveMember(unsigned int);
 virtual unsigned char SetMemberName(void*, unsigned int);
 virtual void* GetMemberName(unsigned int);
 virtual void vf20();
 virtual void NotifyObservers();
 virtual void SetFromText(void*);
 virtual void* GetTextInto(void*);
 virtual void* GetText(void*);
 virtual double GetNumber();
 virtual int* GetTypeTag();
 virtual bool SetFromAttribute(void*);
 virtual int GetMemberCount();
 virtual void* CreateMemberIterator(); };
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> {};
}
namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
 virtual ~GUIScene(); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual void OnNotify(void*);
 char pad0[0xc0 - sizeof(SmartData::SmartObject)];
};
class GUICrafting : public GUIScene {
public:
 virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUICrafting(); virtual void OnShow(); virtual void Close();
 SmartData::Attribute<unsigned int,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr0C0;
 SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attr0D0;
};
}
// FUNCTION: 0x00727470
GUI::GUICrafting::~GUICrafting() {
 ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr0D0)->GetAddress_0xC())->DestroyAll(0);
}
