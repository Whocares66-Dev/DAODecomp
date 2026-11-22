#include "Messages/MessageObserver.h"
// IAttribute.cpp supplies both defaults used in the GUITactics vtable.
// Consume their pure specifiers on constants without adding vtable slots.
#define HasMember(arg) HasMember(arg); static const int hasMemberPadding
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPadding
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// These headers carry distinct private definitions of the observer and vector types.
namespace ObserverDeclarations {
#include "Messages/Observer.h"
}
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}

#define Observer ObservableObserver
#define vector ObservableVector
#include "Messages/Observable.h"
#undef vector
#undef Observer
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class M, class L, class S, class N> class Attribute : public IAttribute, public Messages::Observable { public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void*);
    virtual void* GetTextInto(void*);
    virtual void* GetText(void*);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void*);
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual ~SmartObject(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: GUIScene(const GUIScene&); virtual void OnNotify(void*); int pad0[(0xC0-sizeof(SmartData::SmartObject))/4]; };
class GUITactics : public GUIScene { public: GUITactics(const GUITactics& other) : GUIScene(other) { showCount = other.showCount; } virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUITactics(); unsigned int showCount; };
}
// FUNCTION: 0x0072DBD0
void* GUI::GUITactics::Clone() { return new GUITactics(*this); }



