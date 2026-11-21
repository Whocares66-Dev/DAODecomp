// Candidate for 0x0079B0B0 CCTrigger::CCTrigger. Check: python tools/daocheck.py <this file>
#include <intrin.h>

namespace std {
class wstring {
public:
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
template<class T> class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace Math { class Vector4f; }
class CCObject;
class AIMaster {
public:
    int SetAILevel(CCObject* object, unsigned int level);
};

class CClientExoApp {
public:
    char pad[0x1ac];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;
extern unsigned char DAT_00B593FE;

class CGameObject {
public:
    virtual ~CGameObject() {}
    virtual void SetId(unsigned int id) {}
    int pad[5];
};

namespace Messages {
class MessageReceiver {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
    int pad;
};
class Observer {
public:
    virtual void OnNotify(void* m) {}
    virtual void ov() {}
    int observed[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void OnNotify(void* m) {}
};
class Observable {
public:
    virtual ~Observable() {}
    virtual void AddObserver(void* o) {}
    int pad[13];
};
}

namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute; class NamedMemberLookup; class InternalStorage; class ObserverNotification;
template<class T, class U, class V, class W> class Attribute {
public:
    virtual void FindMember();
};
typedef Attribute<ECBase::ECHashMap<unsigned int,IAttribute*,ECBase::ECHashParams<unsigned int> >,NamedMemberLookup,InternalStorage,ObserverNotification> AttrA;
class SmartObject : public Messages::MessageObserver, public AttrA, public Messages::Observable {
public:
    virtual void* GetClassInfo() { return 0; }
    virtual void* Clone() { return 0; }
    virtual void* RegisterClass() { return 0; }
};
}

class SEffectsHolder {
public:
    virtual ~SEffectsHolder() {}
    virtual void ov() {}
    int pad[3];
};

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(unsigned char type, int id);
    virtual ~CCObject() {}
    virtual void SetId(unsigned int id) {}
};

class CCTrigger : public CCObject {
public:
    CCTrigger();
    virtual ~CCTrigger() {}
    int pad0[(0x440 - 0x80) / 4];
    std::wstring linkedTo;
    unsigned char linkedToFlags;
    unsigned char pad45D[3];
    std::wstring keyName;
    int autoRemoveKey;
    int trapOneShot;
    unsigned char cursor;
    unsigned char padc[3];
    float highlightHeight;
    int pointCount;
    Math::Vector4f* points;
    int outlineCount;
    unsigned int* outlineIndices;
    int pad49C;
    int creatorId;
    int unk4A4;
    int unk4A8;
    unsigned short unk4AC;
    unsigned short pad4AE;
    std::vector<unsigned int> unk4B0;
    float minX, maxX, minY, maxY;
    int unk4D0;
    int pad4D4[3];
    float unk4E0, unk4E4, unk4E8;
    int unk4EC;
    float unk4F0, unk4F4, unk4F8;
    int unk4FC;
    int spawnHandled;
};

// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger() : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0),
    highlightHeight(0.1f), pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1),
    unk4A4(-1), unk4A8(-1), unk4AC(0), unk4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), unk4D0(0)
{
    unk4E0 = 0.0f;
    unk4E4 = 0.0f;
    unk4E8 = 0.0f;
    unk4F0 = 0.0f;
    unk4F4 = 0.0f;
    unk4F8 = 0.0f;
    *(volatile int*)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}
