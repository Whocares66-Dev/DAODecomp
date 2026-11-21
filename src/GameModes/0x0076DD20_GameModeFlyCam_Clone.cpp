#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace Messages {
class MessageReceiver {
public:
    virtual void GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};

class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotify(void* message);
};

class Observable {
public:
    virtual ~Observable() {}
    virtual void AddObserver(void* o);
};
}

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
    int unk20[(0x5c - 0x24) / 4];
    int modeNumber;
    int unk60[(0x84 - 0x60) / 4];
};

class GameModeFlyCam : public GameMode {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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


