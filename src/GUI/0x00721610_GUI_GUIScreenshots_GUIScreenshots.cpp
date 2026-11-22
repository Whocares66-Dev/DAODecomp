// Keep the older observer header's auxiliary declarations separate from the
// canonical MessageObserver bases and the standard library.
#define Observer StandaloneObserver
#define Observable ObserverObservable
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Observable
#undef Observer
#include "Messages/MessageObserver.h"
namespace StandaloneMessageHeaders {
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
// These inherited methods have concrete out-of-line implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
namespace ECBase { template<class K> struct ECHashParams {}; template<class K,class V,class P> struct ECHashMap {}; }
namespace SmartData {
struct NoMemberLookup {}; struct NamedMemberLookup {}; struct IndexedMemberLookup {}; struct InternalStorage {}; struct ObserverNotification {};
template<class T,class L,class S,class N> class Attribute { public: ~Attribute(); int pad[7]; };

}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int token);
virtual ~Attribute();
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
int pad[5]; };
}
namespace SmartData { class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); }; }
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual ~GUIScene(); virtual void OnNotify(void*); virtual void OnShow(); virtual void Close(); virtual void Hide(); char pad0[0xc0-sizeof(SmartData::SmartObject)]; };
class GUIScreenshots : public GUIScene { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIScreenshots(); virtual void RefreshData(); virtual void OnShow(); virtual void Close();
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC0,attrDC;
SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> >,SmartData::IndexedMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrF8,attr114,attr130;
}; }
// FUNCTION: 0x00721610
GUI::GUIScreenshots::~GUIScreenshots() {}


