// Candidate for 0x0064A100 ClientAIMaster::UpdateObjectsPaused.

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template<class T> class ECList {
public:
    int unk0[4];
    T& GetFirst(void* iterator);
    T& GetNext_0xC(void* iterator);
};
}

class CCCreature;
class CCObject;

class CCObject {
public:
    virtual ~CCObject() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature* vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual CCObject* vf24();
    bool ApplyFade(bool force);
    void UpdateFade();
};

class CCCreature : public CCObject {
public:
    void UpdateModelOnScreen();
    void UpdateSelectionRing(bool force);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class VfxManager {
public:
    static VfxManager* Get();
    void Update(float dt, bool forceWhilePaused);
};

class ClientAIMaster {
public:
    ECBase::ECList<unsigned int> objectIds;
    void* walkCursor[3];
    char pad1[0x5c - 0x1c];
    unsigned char walking;
    void UpdateObjectsPaused();
    void FlushDeferredRemovals();
};

template<class T> struct CastDispatch {
    typedef T* (__thiscall *ObjectCast)(CCObject*);
    volatile ObjectCast* table;
    __forceinline T* Call(CCObject* obj, unsigned slot) const {
        return table[slot](obj);
    }
};
template<class T> __forceinline T* CastObject(CCObject* obj, unsigned slot)
{
    return reinterpret_cast<CastDispatch<T>*>(obj)->Call(obj, slot);
}

// FUNCTION: 0x0064A100
void ClientAIMaster::UpdateObjectsPaused()
{
    walking = 1;
    unsigned int first = objectIds.GetFirst(walkCursor);
    CCObject* obj = g_clientExoApp->GetObjectById(first);
    std::vector<void*> events(0);
    while (obj != 0) {
        if (CastObject<CCCreature>(obj, 4) != 0) {
            CastObject<CCCreature>(obj, 4)->UpdateModelOnScreen();
            CastObject<CCCreature>(obj, 4)->UpdateSelectionRing(false);
            CastObject<CCCreature>(obj, 4)->ApplyFade(false);
        }
        if (CastObject<CCObject>(obj, 9) != 0) {
            CastObject<CCObject>(obj, 9)->ApplyFade(false);
        }
        obj->UpdateFade();
        unsigned int id = objectIds.GetNext_0xC(walkCursor);
        obj = g_clientExoApp->GetObjectById(id);
    }
    walking = 0;
    FlushDeferredRemovals();
    float dt = 0.0f;
    VfxManager::Get()->Update(dt, false);
}
