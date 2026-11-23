#define DAO_GFF_WSTRING_OPERATIONS
#define DAO_GUI_WSTRING_OPERATIONS
#include "GraphicsStructures/SelectionBox.h"
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include <vector>
namespace std {
template<> class vector<unsigned int> {
public:
    vector(unsigned int n);
    vector(const vector&);
    ~vector();
    int pad[4];
};
}
#undef GetClassInfo
#undef RegisterClass
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
namespace GUI {
class GUISystem;
}
extern GUI::GUISystem* g_GUISystem;

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class L, class S, class O> class Attribute {
public:
    __declspec(nothrow) Attribute(const T& value);
    ~Attribute();
    int data[4];
};
template<> class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const ECBase::ECString& value);
    ~Attribute();
    int data[10];
};
}
namespace ECBase { template<class T> class ECHashParams; template<class K,class V,class P> class ECHashMap; }
namespace SmartData {
template<> class Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void* name,unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual void* CreateMemberIterator();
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
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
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
    ECBase::ECString name104;
    ScaleformManager* scaleformManager;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr124;
    virtual ~GUISystem();
};
}

// Own a real ECString in 4-byte-aligned storage. Keeping the storage as ints
// preserves VC8's original EH-only cookie and temporary-constructor code.
class LocalECString {
    int storage[sizeof(ECBase::ECString) / sizeof(int)];
    LocalECString(const LocalECString&);
    LocalECString& operator=(const LocalECString&);
public:
    __forceinline LocalECString(const wchar_t* text) {
        ((ECBase::ECString*)storage)->ECBase::ECString::ECString(text);
    }
    __forceinline ~LocalECString() { value().~ECString(); }
    __forceinline ECBase::ECString& value() { return *(ECBase::ECString*)storage; }
    __forceinline operator const ECBase::ECString&() { return value(); }
    __forceinline const wchar_t* c_str() { return value().c_str(); }
    __forceinline unsigned size() { return value().size(); }
};

// FUNCTION: 0x00524240
GUI::GUISystem::GUISystem() : cachedSceneIds(0), guiVisible(true), field80(0), attr84(LocalECString(L"Default")), attrAC(0), attrBC(0), attrCC(false), unkDC(0), attrE0(false), rect(GUIManager::Get()->GetScreenRect()), viewportFlag(false), name104(L"standard"), scaleformManager(0), attr124(false)
{
    g_GUISystem = this;
    unkDC = new GraphicsStructures::SelectionBox(0xff, 0xcc, 0, 0xff);
    {
        LocalECString s(L"DebugDirtyTokenObservers");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attr124);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
    {
        LocalECString s(L"DebugMoviesUnderMouse");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrE0);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
    {
        LocalECString s(L"TestString");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attr84);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
    {
        LocalECString s(L"TestInt");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrAC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
    {
        LocalECString s(L"TestInt2");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrBC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
    {
        LocalECString s(L"TestBool");
        unsigned int crc = Crc32Wide((void*)s.c_str(), s.size());
        ((SmartData::HashAttr*)((char*)this + 0x1c))->AddMember(crc, &attrCC);
        ((SmartData::HashAttr*)((char*)this + 0x1c))->SetMemberName(&s.value(), crc);
    }
}
