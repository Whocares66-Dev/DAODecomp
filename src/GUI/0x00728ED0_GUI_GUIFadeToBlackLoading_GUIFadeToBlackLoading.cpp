
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
// MessageObserver.h provides its own versions of both base classes.
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}
struct SceneStringStorage {
    unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)];
};
inline void* operator new(size_t, SceneStringStorage& storage) throw() { return &storage; }

// Keep the constructor's temporary strings in word-aligned storage.
class SceneString {
public:
    __forceinline SceneString(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline ~SceneString() { get().~basic_string(); }
    __forceinline std::wstring& get() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline operator const std::wstring&() { return get(); }
private:
    SceneStringStorage storage;
};

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
class TokenSubobject {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void SetToken(std::wstring* name, unsigned int hash);
};
class TokenManager {
public:
    void SetObject(unsigned int hash, void* obj);
    int pad0;
    TokenSubobject sub;
    static TokenManager* Get();
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    void RegisterText(const std::wstring& name);
};

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class Map, class Lookup, class Storage, class Notify> class Attribute {
public:
    virtual void* FindMember();
    virtual ~Attribute() {}
};
class AttrOther {
public:
    virtual ~AttrOther() {}
    int unk4[3];
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrOther {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject() {}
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
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual ~GUIScene();
    virtual void OnNotify(void* attribute);
    int pad[(0xA0 - 0x30) / 4];
    unsigned int behaviourMask;
    int pad2[(0xC0 - 0xA4) / 4];
};
}

namespace GUI {
class GUIFadeToBlackLoading : public GUI::GUIScene {
public:
    GUIFadeToBlackLoading();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual Messages::MessageObserver* Clone();
    virtual int RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIFadeToBlackLoading();
    virtual void OnShow();
    bool unkC0;
};
}

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading()
    : GUI::GUIScene(SceneString(L"FadeToBlackLoading"), SceneString(L"load_fade"), 8, 0, 0)
{
    behaviourMask += 4;
    unkC0 = false;
    {
        SceneString storage(L"GUIFadeToBlackLoading");
        std::wstring& tag = storage.get();
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned int h = Crc32Wide((void*)tag.c_str(), tag.size());
        tm->SetObject(h, this);
        tm->sub.SetToken(&tag, h);
    }
    MessageFactoryRegistry::Get()->RegisterText(SceneString(L"FadeCompleteMessage"));
}

