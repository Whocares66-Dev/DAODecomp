namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10();
    char pad0[0x14];
};

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify();
    virtual void OnNotifierDestroyed();
    virtual ~MessageObserver();
    int pad0[4];
};
}
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K,class V,class P> struct ECHashMap {};
}
namespace SmartData {
struct IAttribute; struct NamedMemberLookup; struct InternalStorage; struct ObserverNotification;
template<class T=unsigned, class N=NamedMemberLookup, class S=InternalStorage, class O=ObserverNotification> class Attribute {
public:
    virtual void FindMember();
    int Get();
};
class SmartObject {
public:
    virtual void GetClassInfo();
    virtual void Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad0;
};
}
class SEffectsHolder {
public:
    virtual ~SEffectsHolder();
    int pad0[13];
};
class EffectsHolder {
public:
    virtual ~EffectsHolder();
};

class Core {
public:
    int pad0[1];
    int begin;
    int end;
    __forceinline unsigned size() const { return begin == 0 ? 0 : (end - begin) >> 2; }
    template<class T> void VectorRemoveValue(T value);
    __forceinline void RemoveValue(void* value, bool checkEmpty) { if (!checkEmpty || size() != 0) VectorRemoveValue<void*>(&value); }
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

class CCModule {
public:
    void RemoveNamedSlot(void* slot, unsigned int id);
};

class AIMaster {
public:
    int ClearAILevel(void* object);
};

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    char pad1[0x1ac - 0xd0];
    AIMaster* aiMaster;
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;
extern unsigned int DAT_00B5940C;
extern unsigned char DAT_00B59409;
void operator_delete(void* p);

class CCObject : public CGameObject, public SmartData::SmartObject, public Messages::MessageObserver,
                 public SmartData::Attribute<ECBase::ECHashMap<unsigned int,SmartData::IAttribute*,ECBase::ECHashParams<unsigned int> > >, public SEffectsHolder, public EffectsHolder {
public:
    virtual ~CCObject();
    char pad0[0x108 - 0x74];
    Core attachedIds;
    char pad1[0x118 - 0x114];
    unsigned int attachedToId;
    char pad2[0x440 - 0x11c];
};

namespace Math { struct Vector4f; }

class CCAreaOfEffectObject : public CCObject {
public:
    char pad0[0x4c8 - 0x440];
    Math::Vector4f* corners;
    char pad1[0x4e0 - 0x4cc];
    std::vector<void*> stampedGridCells;
    virtual ~CCAreaOfEffectObject();
    void FreeStateBuffers();
    void RemoveFromArea();
};

// FUNCTION: 0x007E5770
CCAreaOfEffectObject::~CCAreaOfEffectObject()
{
    CGameObject* obj;
    this->FreeStateBuffers();
    if (this->attachedToId != DAT_00B5940C) {
        CGameObjectArray* objects = g_clientExoApp->stubObject;
        if (objects->GetGameObject(this->attachedToId, &obj) == DAT_00B59409) {
            CGameObject* o = (CGameObject*)obj;
            void* p = o->vf10();
            if (p != 0) {
                {
                    void* item = (void*)((SmartData::Attribute<>*)((char*)this + 4))->Get();
                    ((Core*)((char*)p + 0xb98))->VectorRemoveValue<void*>(&item);
                }
                ((Core*)((char*)p + 0x108))->RemoveValue((void*)((SmartData::Attribute<>*)((char*)this + 4))->Get(), true);
            }
        }
    }
    this->RemoveFromArea();
    if (this->corners != 0) {
        operator_delete(this->corners);
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* module = g_clientExoApp->GetModule();
    if (module != 0) {
        module->RemoveNamedSlot((char*)this + 0xb8, ((SmartData::Attribute<>*)((char*)this + 4))->Get());
    }
}
