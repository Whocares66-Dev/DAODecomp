#include "ECBase/ECString.h"
#include "SmartData/ObserverNotification.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
// Word-aligned storage preserves the original frame without an extra /GS buffer
// cookie. Construction, destruction and access still use the real ECString.
class ScopedString {
    unsigned int storage[sizeof(ECBase::ECString) / sizeof(unsigned int)];
    ScopedString(const ScopedString&);
    ScopedString& operator=(const ScopedString&);
public:
    __forceinline ScopedString(const wchar_t* text) {
        get().ECBase::ECString::ECString(text);
    }
    __forceinline ~ScopedString() { get().ECBase::ECString::~ECString(); }
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline operator const ECBase::ECString&() { return get(); }
};

namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};

struct NamedMemberLookup {};
class IAttribute;

template<class T, class L, class S, class N>
class Attribute {
public:
    ~Attribute();
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x28 / 4];
    ~Attribute();
};

template<>
class Attribute<bool, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    int pad[0x10 / 4];
    ~Attribute();
};
}

namespace SmartData {
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* FindMember();
    virtual ~Attribute();
};

class AttributeHashInner {
public:
    virtual ~AttributeHashInner();
    int pad[(0x38 - 4) / 4];
};

class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public AttributeHashInner {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const ECBase::ECString& name, const ECBase::ECString& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    ECBase::ECString name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int pad1[(0xA8 - 0x9C) / 4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
};

class GUISkills : public GUIScene {
public:
    GUISkills();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUISkills();
    virtual void OnShow();
    virtual void Close();
};
}

namespace SmartData {
class TokenSub {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Register(ECBase::ECString* name, unsigned int id);
};

class TokenManager {
public:
    static TokenManager* Get();
    int unk0;
    TokenSub sub;
    void SetObject(unsigned int id, void* obj);
};
}

unsigned int Crc32Wide(void* data, int length);

#pragma inline_depth(16)
// FUNCTION: 0x0072FD10
GUI::GUISkills::GUISkills()
    : GUIScene(ScopedString(L"Skills"), ScopedString(L"skills"), 3, 10, 4)
{
    ScopedString tagStorage(L"GUISkills");
    ECBase::ECString& tag = tagStorage.get();
    SmartData::TokenManager* mgr = SmartData::TokenManager::Get();
    const wchar_t* p = tag.c_str();
    unsigned int id = Crc32Wide((void*)p, tag.size());
    mgr->SetObject(id, this);
    mgr->sub.Register(&tag, id);
}
