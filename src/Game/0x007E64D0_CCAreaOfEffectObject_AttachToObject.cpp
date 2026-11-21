class CCCreature;

extern const unsigned int DAT_00B5940C;
extern const bool DAT_00B59409;

namespace SmartData {
class Attribute {
    int pad0[3];
    int unkC;
public:
    int Get();
};
}

namespace std {
template<class T> class vector {
    int pad0[4];
public:
    void push_back(const T& value);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    int FindOrAppend(const T& value);
};
}

// The vector is passed in ECX and the address of its element is passed on the stack.
template<class T> struct StackReference {
    const T& value;
};

template<class T> __forceinline StackReference<T> StackRef(const T& value)
{
    StackReference<T> reference = { value };
    return reference;
}

namespace Core {
template<class T> void __fastcall VectorRemoveValue(std::vector<T>& values, StackReference<T> key);
template<class T> int __fastcall VectorIndexOf(const std::vector<T>& values, StackReference<T> key);
}

class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* vf10();
    SmartData::Attribute objectId;
    unsigned char typeId;
    char pad15[3];
};

class CGameObjectArray {
public:
    bool GetGameObject(unsigned int id, CGameObject** out);
};

__forceinline CCCreature* LookupCreature(CGameObjectArray* objects, unsigned int id, CGameObject*& raw)
{
    if (objects->GetGameObject(id, &raw) == DAT_00B59409 && raw)
        return raw->vf10();
    return 0;
}

class CClientExoApp {
public:
    char pad0[0xcc];
    CGameObjectArray* stubObject;
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class CCObject : public CGameObject {
public:
    char pad18[0x118 - 0x18];
    unsigned int attachedToId;
    char pad11C[0x440 - 0x11c];
    void RemoveAttachedObject(unsigned int objectId);
    void AddAttachedObject(unsigned int objectId);
};

class CCCreature : public CCObject {
public:
    char pad440[0xb98 - 0x440];
    std::vector<unsigned int> ownedAreasOfEffect;
    ECBase::ECDynArray<unsigned int> triggerSet;
};

class CCAreaOfEffectObject : public CCObject {
public:
    void AttachToObject(unsigned int ownerId);
};

// FUNCTION: 0x007E64D0
void CCAreaOfEffectObject::AttachToObject(unsigned int ownerId)
{
    struct {
        CGameObject* raw;
        unsigned int key;
    } locals;

    if (attachedToId != DAT_00B5940C) {
        CCCreature* oldOwner = LookupCreature(g_clientExoApp->stubObject, attachedToId, locals.raw);
        if (oldOwner) {
            locals.key = objectId.Get();
            Core::VectorRemoveValue(reinterpret_cast<std::vector<void*>&>(oldOwner->ownedAreasOfEffect),
                                    StackRef(reinterpret_cast<void*&>(locals.key)));
            oldOwner->RemoveAttachedObject(objectId.Get());
        }
    }

    CCCreature* owner = LookupCreature(g_clientExoApp->stubObject, ownerId, locals.raw);
    if (owner) {
        locals.key = objectId.Get();
        if (Core::VectorIndexOf(owner->ownedAreasOfEffect, StackRef(locals.key)) == -1)
            owner->ownedAreasOfEffect.push_back(locals.key);
        owner->AddAttachedObject(objectId.Get());
        if (g_clientExoApp->GetGameMode() == 9) {
            locals.key = objectId.Get();
            owner->triggerSet.FindOrAppend(locals.key);
        }
    }
    attachedToId = ownerId;
}

