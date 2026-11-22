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

namespace GUI { class GeneralScoreboardEntry; }
namespace ECBase { class unk_ptr; template<class T> class ECDynArray { public: void DestroyAll(char); }; template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup; class IndexedPointerMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public: virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
    int pad[12]; };
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
template<> class Attribute<ECBase::ECDynArray<GUI::GeneralScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: ~Attribute(); ECBase::ECDynArray<ECBase::unk_ptr>* Get(); int pad[7]; };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual ~GUIScene(); virtual void OnNotify(void*); virtual void OnShow(); virtual void Close(); virtual void Hide(); int pad[(0xc0-0x58)/4]; };
class GUIGeneralScoreboard : public GUIScene { public: SmartData::Attribute<ECBase::ECDynArray<GeneralScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUIGeneralScoreboard_data; virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIGeneralScoreboard(); virtual void OnShow(); virtual void Close(); };
}
// FUNCTION: 0x0072D7B0
GUI::GUIGeneralScoreboard::~GUIGeneralScoreboard() { GUIGeneralScoreboard_data.Get()->DestroyAll(0); }

