#include "ECBase/ECString.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"

// The standalone reconstructions expose alternate declarations of the two
// bases (and of vector). Keep those separate from MessageObserver's bases.
#define Messages StandaloneMessages
#define std ObserverContainers
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#undef std
#undef Messages

namespace ECBase {
    // String arrays use an out-of-line element-wise copy, not the shallow
    // pointer-array copy provided by the Observer reconstruction.
    template<> class ECDynArray<ECString> : public std::vector<ECString> {
    public:
        ECDynArray(const ECDynArray& other);
    };
    template<class T> class ECHashParams;
    template<class K, class V, class P> class ECHashMap;
}
namespace SmartData { class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification; template<class A, class B, class C, class D> class Attribute { public: virtual void FindMember(); virtual ~Attribute(); }; }

class AttrBase2 {
public:
    virtual ~AttrBase2();
};

class GameMode : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public AttrBase2 {
public:
    GameMode(const GameMode& other);
    virtual ~GameMode();
    int pad[(0x84 - 0x24) / 4];
};

class GameModeMovie : public GameMode {
public:
    GameModeMovie(const GameModeMovie& other);
    virtual ~GameModeMovie();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    bool playing;
    char pad1[3];
    ECBase::ECDynArray<ECBase::ECString> movieQueue;
    bool returnToStartMenu;
    bool disabled;
};

// FUNCTION: 0x006DC480
GameModeMovie::GameModeMovie(const GameModeMovie& other)
    : GameMode(other), playing(other.playing), movieQueue(other.movieQueue)
{
    returnToStartMenu = other.returnToStartMenu;
    disabled = other.disabled;
}
