// Candidate for 0x006DC320 GameModeMovie::~GameModeMovie.

#include <string>
#include <vector>
#include "Messages/MessageObserver.h"
// The movie attribute inherits the two default lookup implementations.
// In this header view the signatures are right, but marked pure; keep the
// signatures and attach their zero initializers to constants instead.
#define HasMember(arg) HasMember(arg); static const int hasMemberDefault
#define GetMemberId(arg) GetMemberId(arg); static const int getMemberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember

// The standalone views overlap the base declarations in MessageObserver.h.
namespace ReceiverView {
#include "Messages/MessageReceiver.h"
}
namespace ObserverView {
#include "Messages/Observer.h"
}
// Keep Observable itself in Messages; isolate its private container and
// notification-only observer view from the full declarations above.
#define std ObservableContainers
#define Observer ObservableObserverView
#include "Messages/Observable.h"
#undef Observer
#undef std

namespace std { template<> vector<wstring>::~vector(); }
namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void* CreateMemberIterator();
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
};
}

class GameMode : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual ~GameMode();
    int pad[(0x84 - 0x28) / 4];
};

class GameModeMovie : public GameMode {
public:
    virtual ~GameModeMovie();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    int pad0[(0x88 - 0x84) / 4];
    std::vector<std::wstring> movieQueue;
};

// FUNCTION: 0x006DC320
GameModeMovie::~GameModeMovie()
{
}
