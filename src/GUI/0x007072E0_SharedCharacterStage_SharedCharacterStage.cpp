#include "RIMTreeManager.h"
// IAttribute does not use hash_map; avoid the incompatible STL declarations.
#define _HASH_MAP_
#include "SmartData/IAttribute.h"

namespace std {
    wstring operator+(const wstring& name, const wchar_t* suffix);
}

typedef std::wstring (std::wstring::*AppendSuffix)(const wchar_t*) const;

// LTCG passes the left operand in ECX, like the receiver of a member call.
__forceinline AppendSuffix StringAppendOperation()
{
    union {
        std::wstring (*operation)(const std::wstring&, const wchar_t*);
        AppendSuffix member;
    } call;
    call.operation = &std::operator+;
    return call.member;
}

class __declspec(novtable) CResRef {
public:
    CResRef(const std::wstring&);
    CResRef(const CResRef&);
    ~CResRef();
    void* FromWString(const std::wstring* wstring);
    int pad[0x11];
};

struct __declspec(align(16)) AlignedPos {
    float x;
    float y;
    float z;
};


class __declspec(novtable) CGameObject {
public:
    virtual ~CGameObject();
    int pad0[5];
};

class __declspec(novtable) CResGFF {
public:
    virtual ~CResGFF();
    char pad0[0xb0];
};

class __declspec(novtable) CResARE : public CResGFF {
public:
};

class __declspec(novtable) SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    unsigned char notify;
    unsigned char immediate;
    char pad0[2];
};

namespace Messages {
class __declspec(novtable) MessageReceiver {
public:
    virtual ~MessageReceiver();
    int pad0;
};
class __declspec(novtable) Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char pad0[0x10];
};
class __declspec(novtable) MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class __declspec(novtable) SmartObject : public Messages::MessageObserver {
public:
    virtual ~SmartObject();
};
class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
template<class T, class L, class S, class N> class __declspec(novtable) Attribute { public: virtual void FindMember(); virtual ~Attribute(); };
class __declspec(novtable) AttrMap2 {
public:
    virtual ~AttrMap2();
};
}

class __declspec(novtable) CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrMap2 {
public:
    CCArea(CResRef res, int a, int b);
    CCArea(const CCArea&) {}
    __forceinline CCArea& Init(const std::wstring& s) { this->CCArea::CCArea(CResRef(s), 1, -1); return *this; }
    virtual ~CCArea();
    void LoadStaticPhysicsFile(void* position);
    void Load();
    char pad0[0x6e8 - 0xf8];
};

class __declspec(novtable) CClientExoApp {
public:
    char pad0[0xc0];
    RIMTreeManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;

class SharedCharacterStage : public CCArea {
public:
    SharedCharacterStage(void* name);
    virtual ~SharedCharacterStage();
    void GatherWaypoints();
    int pad1;
    std::vector<unsigned int> objects;
};

// FUNCTION: 0x007072E0
SharedCharacterStage::SharedCharacterStage(void* name)
    : CCArea(((CCArea*)this)->Init((static_cast<const std::wstring*>(name)->*StringAppendOperation())(L".are")))
{
    ((char*)this)[0x45c] = 0;
    ((char*)this)[0x3fc] = 0;
    RIMTreeManager* mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0) {
        RIMTree* node = mrm->FindNode(name);
        if (node != 0) {
            if (!node->AreAllRimsLoaded()) {
                mrm->RequestLoad(node->parent);
                mrm->Update(0.0);
            }
        }
    }
    Load();
    AlignedPos pos;
    pos.x = 0.0;
    pos.y = 0.0;
    pos.z = 0.0;
    LoadStaticPhysicsFile(&pos);
    GatherWaypoints();
}





