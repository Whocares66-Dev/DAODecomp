
// best attempt, score 4 (0 = match), matched before an upstream rename: only names need updating
unsigned int Crc32Wide(void* data, int length);

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad0;
    wchar_t* ptr;
    int pad1[3];
    unsigned int size;
    unsigned int capacity;
};
}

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

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver() {}
    int unk4;
};

class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer() {}
    int observed[4];
};

class MessageObserver : public Messages::MessageReceiver, public Messages::Observer {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver() {}
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class IAttribute {}; class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GUIFadeToBlackLoading();
    virtual void OnShow();
    bool unkC0;
};
}

// FUNCTION: 0x00728ED0
GUI::GUIFadeToBlackLoading::GUIFadeToBlackLoading()
    : GUI::GUIScene(L"FadeToBlackLoading", L"load_fade", 8, 0, 0)
{
    behaviourMask += 4;
    unkC0 = false;
    {
        std::wstring tag(L"GUIFadeToBlackLoading");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        wchar_t* data = tag.ptr;
        if (tag.capacity < 8) {
            data = (wchar_t*)&tag.ptr;
        }
        unsigned int h = Crc32Wide(data, tag.size);
        tm->SetObject(h, this);
        tm->sub.SetToken(&tag, h);
    }
    MessageFactoryRegistry::Get()->RegisterText(L"FadeCompleteMessage");
}

