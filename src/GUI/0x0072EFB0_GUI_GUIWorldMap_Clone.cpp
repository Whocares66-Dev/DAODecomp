// These slots inherit the concrete implementations used by the object table.
#define INHERITED_SLOT(method, args) method args; static const int method##PureSpecifier
#define HasMember(id) INHERITED_SLOT(HasMember, (id))
#define GetMemberId(name) INHERITED_SLOT(GetMemberId, (name))
#define GetTypeTag() INHERITED_SLOT(GetTypeTag, ())
#define SetFromAttribute(other) INHERITED_SLOT(SetFromAttribute, (other))
#define NotifyObservers() INHERITED_SLOT(NotifyObservers, ())
#include "SmartData/IAttribute.h"
#undef NotifyObservers
#undef SetFromAttribute
#undef GetTypeTag
#undef GetMemberId
#undef HasMember
#undef INHERITED_SLOT
#include "Messages/MessageObserver.h"

// Standalone headers expose different reconstructions of the embedded bases.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute : public IAttribute, public Messages::Observable { public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator(); };
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual ~GUIScene(); virtual void OnNotify(void*); int pad[(0x58-sizeof(SmartData::SmartObject))/4]; };
class GUIWorldMap : public GUIScene { public: GUIWorldMap(const GUIWorldMap& other) : GUIScene(other) {} virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual void RegisterMessageHandlers(); virtual ~GUIWorldMap(); virtual void Close(); int pad[(0xc0-sizeof(GUIScene))/4]; };
}
// FUNCTION: 0x0072EFB0
void* GUI::GUIWorldMap::Clone() { return new GUIWorldMap(*this); }
