#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// Candidate for 0x0069A140 CCObject::~CCObject.
#include "CGameObject.h"
#include "Messages/IObservable.h"
#include "ObjectTimer.h"  // verified class header (tools/adopt.py)
#include "AnimationRequest.h"  // verified class header (tools/adopt.py)

void operator_delete(void* p);
class TlkString { public: int pad[13]; };

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};
template<class T> class vector {
public:
    int pad;
    T* first;
    T* last;
    T* end;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    void _Tidy() throw();
    ~vector() throw() { ((vector<void*>*)this)->_Tidy(); }
};
template<class T> class list {
public:
    int pad[4];
    ~list() throw();
};
template<class K> class set {
public:
    int pad;
    void* head;
    unsigned int size;
    struct iterator { set* owner; int* node;
        iterator(set* o, int* n) : owner(o), node(n) {}
    };
    iterator erase(iterator a, iterator b);
    __forceinline ~set() {
        int* piVar3 = (int*)head;
        erase(iterator(this, (int*)*piVar3), iterator(this, piVar3));
        operator_delete(head);
        head = 0;
        size = 0;
    }
};
}
void operator_delete(void* p);

namespace ECBase {
class ECString { public: int pad[2]; };
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    void RemoveAt(unsigned int index);
    unsigned int size() const { return std::vector<T>::size(); }
    T& operator[](unsigned int i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}

namespace SmartData {
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ExternalStorage {};
class ObserverNotification {};
template<> class Attribute<::TlkString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    ~Attribute();
    int pad[0x34 / 4];
};
// The inherited observer and named-member attribute account for the vptrs
// at object offsets 18, 20, 34 and 38.
}
namespace Messages {
class MessageReceiver {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass();
 virtual void RegisterMessageHandlers(); virtual ~MessageReceiver(); int unk4;
};
class Observer {
public:
 virtual void OnNotify(void*); virtual void OnNotifierDestroyed(void*); virtual ~Observer();
 int unk4[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public: virtual void OnNotify(void*); virtual ~MessageObserver();
};
}
namespace Messages { class Observable : public IObservable { public: virtual ~Observable(); virtual void AddObserver(void*); virtual void RemoveObserver(void*); virtual void NotifyObservers(void*); }; }
namespace ECBase { template<class K, class V, class P> class ECHashMap {}; template<class K> class ECHashParams {}; }
namespace SmartData {
class IAttribute { public: virtual void* FindMember(); virtual ~IAttribute(); };
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
 virtual void* FindMember(); virtual ~Attribute();
 int unk8[13];
};
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
 virtual void* GetClassInfo(); virtual void* Clone(); virtual void* RegisterClass(); virtual ~SmartObject();
};
}
class EffectsHolder { public: virtual ~EffectsHolder() {} };
class SEffectsHolder : public EffectsHolder {
public: virtual void vf04(); virtual ~SEffectsHolder() {} void RemoveAllEffectsAndDropQuiet();
};

typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrId;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrFloat;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrBool;
typedef SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrTlk;
typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> AttrExtStr;


class CommandPool {
public:
    void ReleaseQueue(void* listQueue);
    void Release(void* p);
};
class CSCommandHandler { public: int pad0; CommandPool pool; };
class AIMaster { public: char pad[0x6C]; CSCommandHandler* commandHandler; };
class CCObject;
class ClientAIMaster { public: int UnregisterObject(CCObject* object); };
class CGameObjectArray { public: bool RemoveObject(unsigned int id); };
class CClientExoApp {
public:
    char pad[0xC4];
    ClientAIMaster* clientAIMaster;
    int unkC8;
    CGameObjectArray* objectArray;
    char pad2[0x1AC - 0xD0];
    AIMaster* aiMaster;
};
extern CClientExoApp* g_clientExoApp;

class CAmbientDialogManager {
public:
    static CAmbientDialogManager* Get();
    void Clear(unsigned int id, char flag, int n);
};
class CCObject;
class ObjectMap { public: void EraseAllWithValue(CCObject* owner); };
class FloatyLayer : public ObjectMap { public: static FloatyLayer* Get(); };
class CurrentActionQueue {
public:
    void ReleaseSubActions();
    ~CurrentActionQueue();
};
class CScriptEvent { public: virtual ~CScriptEvent(); };
class AnimBase { public: virtual ~AnimBase(); };
class EffectList { public: ~EffectList(); };


class Command { public: char pad[4]; };
class CCommand { public: char pad[4]; };
class ScriptVariableTable { public: ~ScriptVariableTable(); char pad[0xD8]; };
class VfxManager {
public:
    static VfxManager* Get();
    void RemoveEffectsOfObject(unsigned int id, bool stop);
};
class Core {
public:
    int pad;
    void** first;
    void** last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    template<class T> void VectorRemoveValue(T value);
};
class Stub { public: void NoOp(); };
void operator_delete(void* p);

template<class T> __forceinline void DeleteAndClear(T*& ptr) { if (ptr) { delete ptr; ptr = 0; } }

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual ~CCObject();
    virtual void SaveToStruct(void*);
    virtual unsigned char LoadPlacementFromStruct(void*, int);
    virtual int ReadFields(void*, void*, void*);
    virtual void GetDebugString(void*);
    void SetSceneControlled(unsigned char scene);
    CCObject* GetObjectById(unsigned int objectId);
    char pad_0074[0x78 - 0x74];
    AttrExtStr tagAttribute;
    AttrFloat worldPositionX;
    AttrFloat worldPositionY;
    AttrFloat worldOrientationY;
    std::wstring tagText;
    AttrTlk nameAttribute;
    ECBase::ECDynArray<unsigned int> attachedIds;
    unsigned int attachedToId;
    char pad_011C[0x154 - 0x11C];
    AnimBase* animBase;
    EffectList* effectList;
    std::list<unsigned int>* projectileQueue;
    char pad_0160[0x164 - 0x160];
    int field164;
    ECBase::ECDynArray<AnimationRequest*> animationRequestsOnce;
    ECBase::ECDynArray<AnimationRequest*> animationRequestsLooping;
    char pad_0188[0x1CC - 0x188];
    std::wstring w4;
    std::wstring w3;
    std::wstring w2;
    std::wstring w1;
    char pad_023C[0x254 - 0x23C];
    unsigned int areaId;
    char pad_0258[0x25C - 0x258];
    AttrBool mapNoteVisibleAttribute;
    std::wstring eventScriptName;
    char pad_0288[0x28C - 0x288];
    std::set<int> disabledEvents;
    std::vector<void*> eventListeners;
    CScriptEvent* currentScriptEvent;
    CScriptEvent* redirectedEvent;
    char pad_02B0[0x2B8 - 0x2B0];
    ObjectTimer* objectTimer;
    char pad_02BC[0x2C8 - 0x2BC];
    Command* previousCommand;
    std::list<CCommand*> commandQueue;
    CurrentActionQueue* currentActionQueue;
    ScriptVariableTable scriptVariables;
    char pad_03B8[0x431 - 0x3B8];
    unsigned char registeredInWorld;
};

// FUNCTION: 0x0069A140
CCObject::~CCObject()
{
    AttrId* attr = &CGameObject_data;
    unsigned int uStack_1c;
    unsigned int uVar4 = attr->Get();
    CAmbientDialogManager::Get()->Clear(uVar4, 0, 1);
    FloatyLayer::Get()->EraseAllWithValue(this);
    CClientExoApp* app = g_clientExoApp;
    if (app != 0) {
        AIMaster* ai = app->aiMaster;
        if (ai != 0) {
            CSCommandHandler* handler = ai->commandHandler;
            _ReadWriteBarrier();
            CommandPool* pool = &handler->pool;
            _ReadWriteBarrier();
            pool->ReleaseQueue(&commandQueue);
            if (previousCommand != 0) {
                pool->Release(&previousCommand);
            }
        }
    }
    if (currentActionQueue != 0 && g_clientExoApp != 0 && g_clientExoApp->aiMaster != 0) {
        currentActionQueue->ReleaseSubActions();
        CurrentActionQueue* q = currentActionQueue;
        if (q != 0) {
            q->~CurrentActionQueue();
            operator_delete(q);
        }
        currentActionQueue = 0;
    }
    DeleteAndClear(currentScriptEvent);
    DeleteAndClear(redirectedEvent);
    DeleteAndClear(animBase);
    SEffectsHolder::RemoveAllEffectsAndDropQuiet();
    if (effectList != 0) {
        delete effectList;
        effectList = 0;
    }
    if (projectileQueue != 0) {
        delete projectileQueue;
        projectileQueue = 0;
    }
    if (attachedToId != 0xffffffff) {
        CCObject* o = GetObjectById(attachedToId);
        if (o != 0) {
            uStack_1c = attr->Get();
            Core* h = (Core*)((char*)o + 0x108);
            if (h->size() != 0) {
                h->VectorRemoveValue<void*>(&uStack_1c);
            }
        }
    }
    for (unsigned int i = 0; i < attachedIds.size(); i++) {
        CCObject* o = GetObjectById(attachedIds[i]);
        if (o != 0) {
            ((CCObject*)o)->attachedToId = 0xffffffff;
        }
    }
    if (g_clientExoApp != 0 && g_clientExoApp->aiMaster != 0) {
        if (registeredInWorld != 0) {
            g_clientExoApp->clientAIMaster->UnregisterObject(this);
            registeredInWorld = 0;
        }
        areaId = 0xffffffff;
        unsigned int aid = CGameObject_data.Get();
        CGameObjectArray* objects = g_clientExoApp->objectArray;
        objects->RemoveObject(aid);
    }
    while (animationRequestsOnce.size() != 0) {
        operator_delete(animationRequestsOnce[animationRequestsOnce.size() - 1]);
        ((ECBase::ECDynArray<unsigned int>*)&animationRequestsOnce)->RemoveAt(animationRequestsOnce.size() - 1);
    }
    if (objectTimer != 0) {
        ObjectTimer* timer = objectTimer;
        ((Stub*)timer)->NoOp();
        operator_delete(timer);
        objectTimer = 0;
    }
    unsigned int id2 = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(id2, true);
    SetSceneControlled(0);
}
