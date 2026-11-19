struct TlkString;

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;

template<class T, class A, class B, class C>
class Attribute {
public:
    Attribute(const Attribute& other);
    virtual ~Attribute();
    char pad[0x10 - 4];
};
}

namespace GUI {
class BaseA {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    int pad;
};

class BaseB {
public:
    virtual void OnNotified(void* attribute);
    virtual ~BaseB();
    char pad[0x10];
};

class BaseC {
public:
    virtual ~BaseC();
};

class BaseD {
public:
    virtual ~BaseD();
};

class GUIScene : public BaseA, public BaseB, public BaseC, public BaseD {
public:
    GUIScene(const GUIScene& other);
    virtual void OnNotified(void* attribute);
    char pad[0xc0 - 0x24];
};

class GUILoading : public GUIScene {
public:
    GUILoading(const GUILoading& other);
    virtual ~GUILoading();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUILoading_data;
};
}

// FUNCTION: 0x00728690
GUI::GUILoading::GUILoading(const GUILoading& other)
    : GUIScene(other), GUILoading_data(other.GUILoading_data)
{
}
