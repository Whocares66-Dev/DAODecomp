#define DAO_ADOPT_STORE_TYPES

// best attempt, score 39 (0 = match), Claude Haiku 5.5: score 39 (11 bytes differ, first at +0x107): frame 0x80, EH states, temps, vptr stores, mem-init order (GUIScene(L"Loading", L"load_town",...) with implicit temps, LocString temp with TlkAttr dtor, LocString size 0x28) all match. Remaining: register swap in body: original keeps TokenManager* in ebx and key in ebp; mine has tm in ebp, key in ebx. Tried declaration orders (tm first, key first, tm declared before name, const locals): no change. Suspect a different source shape for the Get/Crc block. Also aux vtable-name warnings for stand-ins (AttrBase slots should be SmartData::Attribute<ECHashMap...>::AddMember/SetMemberName; TlkAttr ctor is SmartData::Attribute<TlkString...>::Attribute). Stand-ins: wstring has 4 bytes before its buffer (buf at +4, size +0x14, cap +0x18); c_str uses unsigned cap<8 with ptr preloaded.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    int unk0;
    union { wchar_t* ptr; int storage[4]; };
    int len;
    unsigned int cap;
    basic_string(const wchar_t*);
    ~basic_string();
    const wchar_t* c_str() const { wchar_t* p = ptr; if (cap < 8) p = (wchar_t*)&ptr; return p; }
    int size() const { return len; }
};
}
class TlkString;
namespace ECBase { template<class K, class V, class P> class ECHashMap; template<class K> class ECHashParams; }

class LocString {
public:
    LocString();
    void* self() { return this; }
    int unk0;
    int unk4;
    std::wstring text;
    int unkEnd;
};

namespace SmartData {
struct NoMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };

class AttrSub {
public:
    virtual ~AttrSub();
};

class NamedMemberLookup {};
template<class T, class L, class S, class N> class Attribute;
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBase;
template<> class Attribute<TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public: Attribute(void*); ~Attribute(); int pad[10];
};

class SmartAttr : public AttrBase, public AttrSub {
public:
    int pad[13];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver, public SmartAttr {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned int key, void* obj);
    int unk0;
    SmartAttr data;
};
}

namespace GUI {
class GUIScene : public SmartData::SmartObject {
public:
    GUIScene(const std::wstring& name, const std::wstring& filename, int layer, unsigned int b, unsigned int flags);
    virtual ~GUIScene();
    virtual void OnNotify(void* message);
    virtual void Close();
    virtual void Hide();
    int pad58[(0xc0 - 0x58) / 4];
};

class GUILoading : public GUIScene {
public:
    GUILoading();
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> GUILoading_data;
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUILoading();
};
}

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x007289F0
GUI::GUILoading::GUILoading()
    : GUIScene(L"Loading", L"load_town", 8, 5, 0x10),
      GUILoading_data(LocString().self())
{
    {
        std::wstring name(L"GUILoading");
        SmartData::TokenManager* const tm = SmartData::TokenManager::Get();
        const unsigned int key = Crc32Wide(name.cap >= 8 ? (void*)name.ptr : (void*)&name.ptr, name.len);
        tm->SetObject(key, this);
        tm->data.SetMemberName(&name, key);
    }
    {
        std::wstring text(L"LoadingText");
        unsigned int key2 = Crc32Wide(const_cast<wchar_t*>(text.c_str()), text.size());
        SmartData::AttrBase* ab = static_cast<SmartData::SmartAttr*>(this);
        ab->AddMember(key2, &GUILoading_data);
        ab->SetMemberName(&text, key2);
    }
}

