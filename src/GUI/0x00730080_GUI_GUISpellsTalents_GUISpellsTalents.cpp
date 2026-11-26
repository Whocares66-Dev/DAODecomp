#include <windows.h>
#include "ECBase/ECString.h"
#include "SmartData/ObserverNotification.h"
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// MessageObserver supplies the active bases; these headers have standalone views.
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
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

class GUISpellsTalents : public GUIScene {
public:
    GUISpellsTalents();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUISpellsTalents();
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

// Keep string lifetimes in aligned storage so VC8 preserves the caller's EH-only
// cookie frame; all construction, destruction and access use the real ECString.
class ScopedECString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
public:
    __forceinline ScopedECString(const wchar_t* s) {
        // VC8's explicit constructor call avoids placement new's extra EH state.
        get().ECBase::ECString::ECString(s);
    }
    __forceinline ~ScopedECString() { get().~ECString(); }
    __forceinline ECBase::ECString& get() { return *reinterpret_cast<ECBase::ECString*>(storage); }
    __forceinline operator const ECBase::ECString&() { return get(); }
private:
    ScopedECString(const ScopedECString&);
    ScopedECString& operator=(const ScopedECString&);
};

// FUNCTION: 0x00730080
GUI::GUISpellsTalents::GUISpellsTalents()
    : GUIScene(ScopedECString(L"SpellsTalents"), ScopedECString(L""), 3, 10, 4)
{
    ScopedECString tag(L"GUISpellsTalents");
    SmartData::TokenManager* mgr = SmartData::TokenManager::Get();
    const wchar_t* p = tag.get().c_str();
    unsigned int id = Crc32Wide((void*)p, tag.get().size());
    mgr->SetObject(id, this);
    mgr->sub.Register(&tag.get(), id);
}

