// Candidate for 0x0072E3E0 GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard.

#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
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
    int unk28[0x26]; // Preserve the scene extent after adopting Observable.
};

class GUIChampionshipScoreboard : public GUIScene {
public:
    GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other);
    virtual ~GUIChampionshipScoreboard();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIChampionshipScoreboard_data;
};

}

// FUNCTION: 0x0072CC30
GUI::GUIChampionshipScoreboard::GUIChampionshipScoreboard(const GUIChampionshipScoreboard& other)
    : GUIScene(other), GUIChampionshipScoreboard_data(other.GUIChampionshipScoreboard_data)
{
}

