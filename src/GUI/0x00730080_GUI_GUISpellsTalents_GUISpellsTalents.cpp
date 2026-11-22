#include <windows.h>
#include <xstring>
// Preserve the external string construction and destruction used by this caller.
#define throw(...)
#define __forceinline __declspec(noinline)
#pragma optimize("", off)
#include "ECBase/ECString.h"
#pragma optimize("", on)
#undef __forceinline
#undef throw
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"
// MessageObserver supplies the active bases; these headers have standalone views.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
}
namespace ECBase {
template<class T> class ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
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
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual void OnShow();
    virtual void Close();
    virtual void Hide();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    std::wstring name;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> filename;
    int pad1[(0xA8 - 0x9C) / 4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cached;
};

class GUISpellsTalents : public GUIScene {
public:
    GUISpellsTalents();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void Register(std::wstring* name, unsigned int id);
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

// FUNCTION: 0x00730080
GUI::GUISpellsTalents::GUISpellsTalents()
    : GUIScene(L"SpellsTalents", L"", 3, 10, 4)
{
    std::wstring tag(L"GUISpellsTalents");
    SmartData::TokenManager* mgr = SmartData::TokenManager::Get();
    const wchar_t* p = tag._Myres >= 8 ? *(const wchar_t**)tag.buffer : (const wchar_t*)tag.buffer;
    unsigned int id = Crc32Wide((void*)p, tag._Mysize);
    mgr->SetObject(id, this);
    mgr->sub.Register(&tag, id);
}

