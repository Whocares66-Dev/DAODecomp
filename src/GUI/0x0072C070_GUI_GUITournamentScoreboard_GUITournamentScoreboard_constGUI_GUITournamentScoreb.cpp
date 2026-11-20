// Candidate for 0x0072E3E0 GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUI::GUITournamentScoreboard&).

class TlkString;

namespace ECBase { template<class T> struct ECHashParams; template<class K, class V, class P> class ECHashMap; }

namespace SmartData {
class IAttribute;
struct NamedMemberLookup;
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const Attribute& other);
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* o);
    virtual void RemoveObserver(void* o);
    virtual void NotifyObservers(void* m);
    int d[0x27];
};
}

namespace GUI {

class SubA {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    int a;
};

class SubB {
public:
    virtual void OnNotify(void* attribute);
    int b[4];
};

class GUIScene : public SubA, public SubB, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Messages::Observable {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
};

class GUITournamentScoreboard : public GUIScene {
public:
    GUITournamentScoreboard(const GUITournamentScoreboard& other);
    virtual ~GUITournamentScoreboard();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUITournamentScoreboard_data;
};

}

// FUNCTION: 0x0072C070
GUI::GUITournamentScoreboard::GUITournamentScoreboard(const GUITournamentScoreboard& other)
    : GUIScene(other), GUITournamentScoreboard_data(other.GUITournamentScoreboard_data)
{
}

