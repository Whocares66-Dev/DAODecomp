#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/MessageObserver.h"
#include "Messages/Observable.h"

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
 class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute() {}
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
}

class GameMode : public Messages::MessageObserver, public SmartData::ObjectAttribute, public Messages::Observable {
public:
    GameMode(const GameMode& other);
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    int unk20[(0x5c - 0x28) / 4];
    int modeNumber;
    int unk60[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeFlyCam() {}
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf28();
};

// FUNCTION: 0x0076DD20
void* GameModeFlyCam::Clone()
{
    return new GameModeFlyCam(*this);
}
