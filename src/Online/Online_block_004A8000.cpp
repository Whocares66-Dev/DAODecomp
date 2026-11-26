#include "ECResMan/ResMan.h"
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECResMan {

ResMan* __cdecl Manager();
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    void* At(unsigned int index);
    unsigned int size() const {
        return begin == 0 ? 0 : (unsigned int)(end - begin);
    }
    T& vec_at(unsigned int i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return begin[i];
    }
    T& operator[](unsigned int i) {
        if (begin == 0 || !(i < size()))
            return s_default;
        return vec_at(i);
    }
    int unk0;
    T* begin;
    T* end;
    static T s_default;
};
}

class DADM {
public:
    struct MessageEntry {
        char pad0[0x58];
        int type58;
    };
    void RequestInstall(void* message);
    void StartQueuedInstalls();
    char pad0[0x15d];
    unsigned char active15d;
    char pad1[0x19c - 0x15e];
    ECBase::ECDynArray<MessageEntry*> messages;
};

class WalletObject {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21(int value);
};

class ContentManager {
public:
    int pad0[0x18c / 4];
    WalletObject wallet;
    void SetWalletBalance(int value);
};

// These independently verified headers contain conflicting dependency declarations.
// Keep their declarations isolated while using MessageObserver's complete base layout.
namespace ECBase {
class ECString;
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams {};
}

namespace SmartData {
class NoMemberLookup;
class InternalStorage;
class ObserverNotification;
class NamedMemberLookup;
class IAttribute;

template<class T, class A, class B, class C>
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace SmartData {
class AttrBase {
public:
    virtual void* FindMember();
};
class AttrSub {
public:
    virtual ~AttrSub();
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public AttrBase, public AttrSub {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class PRCContent : public SmartData::SmartObject {
public:
    virtual ~PRCContent();
    char pad0[0x58 - 0x24];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a78;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a88;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> a98;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> aA8;
};

// From src/Online/0x004A84F0_DADM_StartQueuedInstalls.cpp
// FUNCTION: 0x004A84F0
void DADM::StartQueuedInstalls()
{
    if (active15d == 0)
        return;
    if (ECResMan::Manager() == 0)
        return;
    if (*(int*)ECResMan::Manager() > 0)
        return;
    for (unsigned int index = 0; index < messages.size(); ++index) {
        if (messages[index]->type58 == 0xc) {
            if (ECResMan::Manager() == 0)
                return;
            if (*(int*)ECResMan::Manager() > 0)
                return;
            RequestInstall(*(void**)messages.At(index));
        }
    }
}

// From src/Online/0x004A9550_ContentManager_SetWalletBalance.cpp
// FUNCTION: 0x004A9550
void ContentManager::SetWalletBalance(int value)
{
    wallet.unk21(value);
}

// From src/Online/0x004A9D20_PRCContent_PRCContent.cpp
// FUNCTION: 0x004A9D20
PRCContent::~PRCContent()
{
}
