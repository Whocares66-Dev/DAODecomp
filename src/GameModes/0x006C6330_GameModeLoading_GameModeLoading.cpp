#include <vector>
#include <hash_map>

// These independently verified headers carry different legacy library views.
// Keep those auxiliary declarations separate in this translation unit.
#define std LoadingStateStd
#include "GameModeLoadingState.h"  // verified class header (tools/adopt.py)
#undef std
#define std ResourcesStd
#define Stub ResourcesStub
#include "Resources.h"
#undef Stub
#undef std
#define std ArrivalStd
#include "ArrivalPoint.h"
#undef std
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageReceiver.h"
#define std ObserverStd
#define Observable ObserverObservable
#include "Messages/Observer.h"
#undef Observable
#undef std
#define MessageReceiver MessageObserverReceiver
#define Observer MessageObserverObserver
#include "Messages/MessageObserver.h"
#undef Observer
#undef MessageReceiver
// These two vtable entries resolve to IAttribute implementations in this
// binary, rather than _purecall. Retain the header signatures and consume
// their pure specifiers as constant initializers (no object storage).
#define HasMember(arg) HasMember(arg); static const int hasMemberPureFlag
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdPureFlag
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define std ObservableStd
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class L, class S, class N> class Attribute : public IAttribute {
public:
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
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
    int gmPad[(0x84 - 0x28) / 4];
};

class GameModeLoading : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);

    int loadKind;
    int pad0[(0x90 - 0x88) / 4];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* state;
    Resources resources;
};

void __cdecl operator_delete(void* p);

// FUNCTION: 0x006C6330
GameModeLoading::~GameModeLoading()
{
    GameModeLoadingState* s = state;
    if (s != 0) {
        s->~GameModeLoadingState();
        operator_delete(s);
        state = 0;
    }
}
