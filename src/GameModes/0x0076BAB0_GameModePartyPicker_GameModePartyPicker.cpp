#include <stddef.h>

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count = 0);
    vector(const vector& other);
    void _Tidy();
    void resize(unsigned int);
    ~vector() { _Tidy(); }
};

class wstring {
public:
    int pad0;
    union {
        wchar_t* ptr;
        wchar_t buf[8];
    };
    int size;
    unsigned int capacity;
    wstring(const wchar_t* s);
    wstring();
    ~wstring();
    const wchar_t* data() const { const wchar_t* p = ptr; if (capacity < 8) p = buf; return p; }
};
}

class StageEntry;
class ObjectIDArrayMemberLookup {};

namespace ECBase {
template<class K, class V, class P> class ECHashMap {};
template<class T> class ECHashParams {};
template<class T> class ECDynArray : public std::vector<T> { public: ECDynArray(unsigned int); };
class ECString {
public:
    char pad[40];
    void Assign(const wchar_t* s);
};
}

namespace SmartData {
class NoMemberLookup {}; class IndexedMemberLookup {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class IAttribute { public: virtual void* FindMember(unsigned int); virtual ~IAttribute(); virtual int HasMember(unsigned int); virtual void AddMember(unsigned int, void*); virtual void RemoveMember(unsigned int); virtual unsigned char SetMemberName(void*, unsigned int); };
template<class A, class B, class C, class D> class Attribute {
public:
    int pad[(sizeof(A) == 40 ? 0x28 : 0x1c) / 4 - 1];
    Attribute();
    template<class T> Attribute(const T& value);
    void* GetAddress();
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void Notify();
    ~Attribute();
};

class TokenInner {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void SetName(void* name, unsigned int key);
};

class TokenManager {
public:
    int pad0;
    TokenInner inner4;
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
};
}

unsigned int Crc32Wide(const wchar_t* data, int length);

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
}
typedef SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrHashBase;

class AttrThird {
public:
    virtual ~AttrThird();
};

class GameMode : public Messages::MessageObserver, public AttrHashBase, public AttrThird {
public:
    char pad[0x5c - 0x24];
    int modeNumber;
    char pad2[0x84 - 0x60];
    GameMode(int a, void* b);
    GameMode(const GameMode& other);
    virtual ~GameMode();
};

class GameModePartyPicker : public GameMode {
public:
    GameModePartyPicker(int a, void* b);
    GameModePartyPicker(const GameModePartyPicker& other);
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    void* stageScene;
    std::vector<StageEntry> v88;
    bool finished;
    char pad9c[0x9c - 0x99];
    StageEntry* hoveredEntry;
    bool showing;
    bool leaving;
    short chosenCount;
    char padA4[0xb0 - 0xa4];
    float savedCameraPosX;
    float savedCameraPosY;
    float savedCameraPosZ;
    float savedCameraPosW;
    float savedCameraOrientationX;
    float savedCameraOrientationY;
    float savedCameraOrientationZ;
    float savedCameraOrientationW;
    float savedCameraFov;
    float phaseTimer;
    double lastSoundTime;
    void* scratchWaypoint;
    std::vector<unsigned int> v0e4;
    std::vector<unsigned int> v0f4;
    std::vector<unsigned int> v104;
    std::vector<unsigned int> v114;
    SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> selectedPartyMember;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mouseOverName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> mouseOverDescription;
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> lockedPartyMembers;
    virtual ~GameModePartyPicker();
};

// FUNCTION: 0x0076BAB0
GameModePartyPicker::GameModePartyPicker(int a, void* b)
    : GameMode(a, b),
      v88(),
      savedCameraPosX(0.0f),
      savedCameraPosY(0.0f),
      savedCameraPosZ(0.0f),
      savedCameraOrientationX(0.0f),
      savedCameraOrientationY(0.0f),
      savedCameraOrientationZ(0.0f),
      savedCameraOrientationW(1.0f),
      lastSoundTime(0.0),
      v0e4(),
      v0f4(),
      v104(),
      v114(),
      selectedPartyMember(std::vector<void*>(0)),
      mouseOverName(std::wstring()),
      mouseOverDescription(std::wstring()),
      lockedPartyMembers(ECBase::ECDynArray<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >(0))
{
    modeNumber = 12;
    stageScene = 0;
    {
        std::wstring name(L"PartyPicker");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int crc = Crc32Wide(name.data(), name.size);
        tm->SetObject(crc, this);
        tm->inner4.SetName(&name, crc);
    }
    ((std::vector<unsigned int>*)selectedPartyMember.GetAddress())->resize(4);
    selectedPartyMember.Notify();
    ((ECBase::ECString*)mouseOverName.GetAddress())->Assign(L"");
    mouseOverName.Notify();
    ((ECBase::ECString*)mouseOverDescription.GetAddress())->Assign(L"");
    mouseOverDescription.Notify();
    {
        std::wstring n1(L"SelectedPartyMember");
        unsigned int k = Crc32Wide(n1.data(), n1.size);
        ((AttrHashBase*)this)->AddMember(k, &selectedPartyMember);
        ((AttrHashBase*)this)->SetMemberName(&n1, k);
    }
    {
        std::wstring n2(L"MouseOverName");
        unsigned int k = Crc32Wide(n2.data(), n2.size);
        ((AttrHashBase*)this)->AddMember(k, &mouseOverName);
        ((AttrHashBase*)this)->SetMemberName(&n2, k);
    }
    {
        std::wstring n3(L"MouseOverDescription");
        unsigned int k = Crc32Wide(n3.data(), n3.size);
        ((AttrHashBase*)this)->AddMember(k, &mouseOverDescription);
        ((AttrHashBase*)this)->SetMemberName(&n3, k);
    }
    {
        std::wstring n4(L"LockedPartyMembers");
        unsigned int k = Crc32Wide(n4.data(), n4.size);
        ((AttrHashBase*)this)->AddMember(k, &lockedPartyMembers);
        ((AttrHashBase*)this)->SetMemberName(&n4, k);
    }
}
