// These headers carry different partial declarations of the same dependencies.
// Keep the complete MessageObserver hierarchy and the library vector under their public names.
#include "Messages/MessageObserver.h"
// This hierarchy inherits both out-of-line IAttribute implementations.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}

#define Observer ObservableHeaderObserver
#define std ObservableHeaderContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

#define Observable ObserverHeaderObservable
#define Observer ObserverHeaderObserver
#define std ObserverHeaderContainers
#include "Messages/Observer.h"
#undef std
#undef Observer
#undef Observable
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
class ObjectIDArrayMemberLookup;
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class U,class V,class W> class Attribute { public: ~Attribute(); int unk[7]; };
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable { public:
    virtual void* FindMember(unsigned int token);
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
    int unkC;
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); int unk2c[11]; };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual void OnNotify(void*); virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); int unk58[26]; };
class GUIItemUpgrade : public GUIScene { public: virtual ~GUIItemUpgrade(); virtual void OnShow(); virtual void Close(); SmartData::Attribute<ECBase::ECDynArray<unsigned int>,ObjectIDArrayMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> attrC0, attrDC; };
}
// FUNCTION: 0x007301A0
GUI::GUIItemUpgrade::~GUIItemUpgrade() {}

