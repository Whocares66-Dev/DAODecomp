#include "GraphicsStructures/SelectionBox.h"
#undef GetClassInfo
#undef RegisterClass
namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int unk0;
    void* ptr;
    int buf3[3];
    unsigned int size;
    unsigned int capacity;
    __forceinline void* c_str() { void* p = ptr; if (capacity < 8) p = &ptr; return p; }
};
template<class T> class vector {
public:
    vector(unsigned int n);
    ~vector();
    int pad[4];
};
}

unsigned int Crc32Wide(void* data, int length);
namespace GUI {
class GUISystem;
}
extern GUI::GUISystem* g_GUISystem;

namespace ECBase {
class ECString : public std::wstring { public: ECString(const wchar_t* s) : std::wstring(s) {} };
}

namespace Messages {
class MessageReceiver {
public:
    int unk4;
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
};
class Observer {
public:
    int observed[4];
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

class IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int,void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*,unsigned int);
};
template<class T, class L, class S, class O> class Attribute {
public:
    __declspec(nothrow) Attribute(const T& value);
    ~Attribute();
    int data[4];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const std::wstring& value);
    ~Attribute();
    int data[10];
};
}
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace Messages { class Observable { public: virtual ~Observable(); virtual void AddObserver(); int unk4; }; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void* name,unsigned int key);
    int pad[(0x3c-0xc)/4];
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> HashAttr;
class SmartObject : public Messages::MessageObserver, public HashAttr {
public:
    SmartObject();
    virtual ~SmartObject();
};
}



struct Rect { int left, top, right, bottom; };
namespace GUI {
class GUIManager {
public:
    static GUIManager* Get();
    Rect GetScreenRect();
};

class ScaleformManager;

}
namespace std {
template<class T> class _Tree {
public:
    void* _Buynode();
    _Tree() { head = _Buynode(); ((unsigned char*)head)[0x15] = 1; ((void**)head)[1] = head; ((void**)head)[0] = head; ((void**)head)[2] = head; size = 0; unk10 = 0; }
    ~_Tree();
    int unk0; void* head; int size; int unkC; int unk10;
};

}
class IGUISystem : public SmartData::SmartObject {};
namespace GUI {
class GUISystem : public IGUISystem {
public:
    GUISystem();
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    std::_Tree<int> scenes;
    std::vector<unsigned int> cachedSceneIds;
    bool guiVisible;
    int field80;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr84;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrAC, attrBC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrCC;
    GraphicsStructures::SelectionBox* unkDC;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrE0;
    Rect rect;
    bool viewportFlag;
    std::wstring name104;
    ScaleformManager* scaleformManager;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr124;
    virtual ~GUISystem();
};
}

// FUNCTION: 0x00524240
GUI::GUISystem::GUISystem() : cachedSceneIds(0), guiVisible(true), field80(0), attr84(ECBase::ECString(L"Default")), attrAC(0), attrBC(0), attrCC(false), unkDC(0), attrE0(false), rect(GUIManager::Get()->GetScreenRect()), viewportFlag(false), name104(L"standard"), scaleformManager(0), attr124(false)
{
    g_GUISystem = this;
    unkDC = new GraphicsStructures::SelectionBox(0xff, 0xcc, 0, 0xff);
    {
        std::wstring s(L"DebugDirtyTokenObservers");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attr124);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"DebugMoviesUnderMouse");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrE0);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"TestString");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attr84);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"TestInt");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrAC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"TestInt2");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrBC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
    {
        std::wstring s(L"TestBool");
        unsigned int crc = Crc32Wide(s.c_str(), s.size);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrCC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s, crc);
    }
}
