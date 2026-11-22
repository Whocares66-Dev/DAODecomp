// These reconstructed headers contain distinct declarations of the same base
// classes. Keep the MessageObserver hierarchy and the full Observable type.
#include "Messages/MessageObserver.h"
// This vtable inherits IAttribute's implementations of these two methods.
// Bind the header's trailing "= 0" to constants so the declarations here
// reflect those inherited entries without adding fields or virtual slots.
#define HasMember(id) HasMember(id); static const int hasMemberDefault
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

namespace ReceiverDeclaration {
#include "Messages/MessageReceiver.h"
}

#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages

#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
namespace ECBase { template<class T> class ECHashParams {}; template<class K,class V,class P> class ECHashMap {}; }
namespace GUI { class TournamentScoreboardEntry; }
namespace ECBase { template<> class ECDynArray<GUI::TournamentScoreboardEntry*> { public: void DestroyAll(char); }; }
namespace SmartData {
class NamedMemberLookup; class IndexedPointerMemberLookup; class InternalStorage; class ObserverNotification;
template<class T,class L,class S,class N> class Attribute;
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
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject(); };
template<> class Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>,IndexedPointerMemberLookup,InternalStorage,ObserverNotification> { public: ~Attribute(); ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>* Get(); };
}
namespace GUI {
class GUIScene : public SmartData::SmartObject { public: virtual void OnShow(); virtual void Close(); virtual void Hide(); virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUIScene(); virtual void OnNotify(void*); int pad0[(0xC0-0x28)/4]; };
class GUITournamentScoreboard : public GUIScene { public: virtual Messages::ClassInfo* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~GUITournamentScoreboard(); SmartData::Attribute<ECBase::ECDynArray<TournamentScoreboardEntry*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification> GUITournamentScoreboard_data; };
}
// FUNCTION: 0x0072C0F0
GUI::GUITournamentScoreboard::~GUITournamentScoreboard() { GUITournamentScoreboard_data.Get()->DestroyAll(0); }
