namespace std {
template<class T> struct vector {
    vector() throw();
    vector(const vector& other) throw();
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
template<class T> class ECDynArray {
public:
    void Clear(int keep);
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class RIMTreeManager {
public:
    char pad0[8];
    void* rootTree;
    int FindNode(void* key);
    void Unload(void* tree);
    bool Update(float seconds);
};

class CClientExoApp {
public:
    char pad0[0xc0];
    RIMTreeManager* moduleResourceManager;
};

extern CClientExoApp* g_clientExoApp;

class CGameObject {
public:
    virtual ~CGameObject();
    int pad0[5];
};

class CResGFF {
public:
    virtual ~CResGFF();
    char pad0[0xb0];
};

class CResARE : public CResGFF {
public:
};

class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    unsigned char notify;
    unsigned char immediate;
    char pad0[2];
};

namespace Messages {
class MessageReceiver {
public:
    virtual ~MessageReceiver();
    int pad0;
};
class Observer {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char pad0[0x10];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver {
public:
    virtual ~SmartObject();
};
class IAttribute {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class L, class S, class N> class Attribute {
public:
    virtual void FindMember();
    virtual ~Attribute();
};
class AttrMap2 {
public:
    virtual ~AttrMap2();
};
}

class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::AttrMap2 {
public:
    virtual ~CCArea();
    void DestroyContents();
    char pad0[0x6e8 - 0xf8];
};

class SharedCharacterStage : public CCArea {
public:
    virtual ~SharedCharacterStage();
    int pad1;
    std::vector<unsigned int> objects;
};

// FUNCTION: 0x007070F0
SharedCharacterStage::~SharedCharacterStage()
{
    ECBase::ECDynArray<unsigned int>* arr = (ECBase::ECDynArray<unsigned int>*)&objects;
    arr->Clear(0);
    DestroyContents();
    RIMTreeManager* mrm = g_clientExoApp->moduleResourceManager;
    if (mrm->rootTree != 0) {
        Stub* s = (Stub*)((char*)this + 0x480);
        void* key = s->GetAddress_0xC();
        int node = mrm->FindNode(key);
        if (node != 0) {
            void* tree = *(void**)(node + 0x58);
            mrm->Unload(tree);
            mrm->Update(0.0f);
        }
    }
}



