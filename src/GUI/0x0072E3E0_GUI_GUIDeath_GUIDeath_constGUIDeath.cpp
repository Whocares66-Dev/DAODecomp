// Candidate for 0x0072E3E0 GUI::GUIDeath::GUIDeath(const GUIDeath&). Check: python tools/daocheck.py <this file>

class TlkString;

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template <class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const Attribute& other);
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
    virtual void OnNotified(void* attribute);
    int b[4];
};

class SubC {
public:
    virtual ~SubC();
};

class GUIScene : public SubA, public SubB, public SubC, public Messages::Observable {
public:
    GUIScene(const GUIScene& other);
    virtual ~GUIScene();
    virtual void OnNotified(void* attribute);
};

class GUIDeath : public GUIScene {
public:
    GUIDeath(const GUIDeath& other);
    virtual ~GUIDeath();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUIDeath_data;
};

}

// FUNCTION: 0x0072E3E0
GUI::GUIDeath::GUIDeath(const GUIDeath& other)
    : GUIScene(other), GUIDeath_data(other.GUIDeath_data)
{
}
