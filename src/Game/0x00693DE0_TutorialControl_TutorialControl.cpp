namespace ECBase { template<class T> class ECDynArray; }
// Candidate for 0x00693DE0 TutorialControl::~TutorialControl.

#define wstring VectorHeaderWideString
#include "Messages/MessageObserver.h"
#undef wstring

#include "StdWString.h"

// Separate overlapping helper declarations in the recovered headers.
#include "Messages/MessageReceiver.h"

#include "Messages/Observable.h"

#include "Messages/Observer.h"

#include <windows.h>
#undef GetClassInfo
#undef RegisterClass
#include <utility>
namespace InputModeStorage { using ::std::pair; }
#define std InputModeStorage
#include "InputModes.h"
#undef std
class Stub {
public:
    void* GetAddress_0xC();
};

class Tutorial;

namespace ECBase {
class unk_ptr;
template<> class ECDynArray<unk_ptr> {
public:
    void DestroyAll(char freeStorage);
};
template <class T> class ECHashParams;
template <class K, class V, class P> class ECHashMap;
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct IndexedPointerMemberLookup {};
class IAttribute;
template <class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
    char pad[0x10];
};
class AttrIface {
public:
    virtual void FindMember();
    virtual ~AttrIface();
};
template <>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public AttrIface, public Messages::Observable {
public:
    virtual void FindMember();
    virtual ~Attribute();
    int padObservable[12];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject(void* unused);
    virtual ~SmartObject();
};

template <>
class Attribute<ECBase::ECDynArray<Tutorial*>, IndexedPointerMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    ~Attribute();
    char pad[0x18];
};

class TokenSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual unsigned int GetHash(const ECBase::ECString& name);
};

class TokenManager {
public:
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
    char pad0[4];
    TokenSub sub;
};
}

class TutorialControl : public SmartData::SmartObject {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~TutorialControl();
    SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr74;
    unsigned char b84;
    int i88;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr8c;
    int i9c;
    int ia0;
};

// The token name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie, as the
// original): an inline helper taking const ECString&.
__forceinline void ClearTokenObject(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->sub.GetHash(name));
}

// The mode name is the caller's temporary, converted from the literal at the call (InputModes::Pop 0x0088F8B0 reads
// it as a string; its address is taken after construction, as in the original).
__forceinline void PopInputMode(const ECBase::ECString& name)
{
    ((InputModes*)InputModes::Get())->Pop((void*)&name);
}

// FUNCTION: 0x00693DE0
TutorialControl::~TutorialControl()
{
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)((Stub*)&attr58)->GetAddress_0xC())->DestroyAll(0);
    attr58.vf9();
    ClearTokenObject(L"Tutorials");
    PopInputMode(L"TrainingTutorialMode");
}
