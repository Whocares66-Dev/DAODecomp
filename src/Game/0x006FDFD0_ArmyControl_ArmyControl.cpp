#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)

#include <string>

// This standard-library operation is out of line in the game.
namespace std {
template<> void vector<void*>::_Tidy() throw();
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DestroyAll(char freeStorage);
    int pad[4];
};
}

// VC8's SDK string contains a character buffer that changes /GS instrumentation.
// Use opaque storage for this local while calling the game's string operations.
class ArmyControlName {
public:
    void FUN_004C2480(const wchar_t* text);
    void FUN_004C0DB0();
    __forceinline ArmyControlName(const wchar_t* text) { FUN_004C2480(text); }
    __forceinline ~ArmyControlName() { FUN_004C0DB0(); }
    int storage[sizeof(std::wstring) / sizeof(int)];
};

struct unk_ptr {};

class ArmyInfo {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual ~ArmyInfo();
};

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}

namespace SmartData {
struct NoMemberLookup {};
struct IndexedPointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};

template<class T>
class Attribute<ECBase::ECDynArray<T>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[7];
};

struct IAttribute;
struct NamedMemberLookup {};

template<class K, class V, class P>
class Attribute<ECBase::ECHashMap<K, V, P>, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
    virtual ~Attribute();
};

class TokenNameTable {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual unsigned int Hash(std::wstring* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    int unk0;
    TokenNameTable names;
};
}

namespace ScriptBackend_ns {}

namespace Messages {
class ObservableBase {
public:
    virtual ~ObservableBase();
};
}

namespace SmartData {
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttributesBase;

class SmartObject : public Messages::MessageObserver, public AttributesBase, public Messages::ObservableBase {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    char pad0[0x58 - 0x24];
};
}

class ArmyControl : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~ArmyControl();
    void ForScript_SetPlotActionSet(int v);
    std::vector<void*> armyInfos;
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armies;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> actionSet;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> enabled;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> newActionSet;
    ArmyInfo* defaultArmyInfo;
};

// FUNCTION: 0x006FDFD0
ArmyControl::~ArmyControl()
{
    {
        ArmyControlName name(L"ArmyControl");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        tm->ClearObject(tm->names.Hash(reinterpret_cast<std::wstring*>(&name)));
    }
    ForScript_SetPlotActionSet(0);
    ((ECBase::ECDynArray<unk_ptr>*)&armyInfos)->DestroyAll(0);
    if (defaultArmyInfo != 0) {
        delete defaultArmyInfo;
        defaultArmyInfo = 0;
    }
}
