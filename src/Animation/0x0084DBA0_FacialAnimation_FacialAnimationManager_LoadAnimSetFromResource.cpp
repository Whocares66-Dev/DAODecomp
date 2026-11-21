#include <windows.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
struct wstring { int pad[7]; };
}

void __cdecl _invalid_parameter_noinfo();

namespace OC3Ent {
namespace Face {
class FxAnimSet {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(int flags);
};
class FxActor {
public:
    void MountAnimSet(FxAnimSet* set, int flag);
};
char FxLoadFromMemory(FxAnimSet* set, void* data, int size, int zero, float tolerance);
}
}

namespace FacialAnimation {
OC3Ent::Face::FxAnimSet* __cdecl CreateFxAnimSet();

class FacialAnimationBlueprint {
public:
    int unk0;
    OC3Ent::Face::FxActor* actor;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    char pad[0x58];
    unsigned char insert(void* key, void** value);
};
}

namespace ECBase {
struct Pair {
    std::wstring first;
    FacialAnimation::FacialAnimationBlueprint* second;
};
struct ListNode {
    ListNode* _Next;
    ListNode* _Prev;
    Pair _Myval;
};
struct ListHead {
    int unk0;
    ListNode* _Myhead;
};
struct ListIter {
    ListHead* node;
    ListNode* cur;
    bool valid;
    ListIter() : node(0), cur(0), valid(false) {}
    bool IsValid() const { return valid; }
    Pair& operator*() {
        ListHead* n = node;
        _ReadWriteBarrier();
        if (n == 0) {
            _invalid_parameter_noinfo();
        }
        ListNode* c = cur;
        _ReadWriteBarrier();
        if (c == n->_Myhead) {
            _invalid_parameter_noinfo();
        }
        return c->_Myval;
    }
};
class ECList {
public:
    int pad[0x44/4];
    FacialAnimation::FacialAnimationBlueprint* defaultValue;
    void FUN_004CD5E0(ListIter* it);
    void Advance(ListIter* p);
    __forceinline FacialAnimation::FacialAnimationBlueprint*& GetValueOrDefault(ListIter& it) {
        if (it.IsValid()) return (*it).second;
        return defaultValue;
    }
};
}

class Resources {
public:
    void* unk0;
    void* Data();
    int Size();
};

namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[8];
    stdext::hash_map<std::wstring, void*> unk8;
    ECBase::ECList unk60;
    bool LoadAnimSetFromResource(void* name, Resources* res);
    __forceinline void MountOn(FacialAnimationBlueprint*& bp, OC3Ent::Face::FxAnimSet* set)
    {
        
        bp->actor->MountAnimSet(set, 0);
    }
};
}

// FUNCTION: 0x0084DBA0
bool FacialAnimation::FacialAnimationManager::LoadAnimSetFromResource(void* name, Resources* res)
{
    Resources* resource = res;
    if (resource->unk0 == 0) {
        return false;
    }
    OC3Ent::Face::FxAnimSet* set = CreateFxAnimSet();
    res = (Resources*)set;
    if (set == 0) {
        return false;
    }
    if (OC3Ent::Face::FxLoadFromMemory(set, resource->Data(), resource->Size(), 0, 0.01f) != 1) {
        set->vf08(1);
        return false;
    }
    if (!unk8.insert(name, (void**)&res)) {
        set->vf08(1);
        return false;
    }
    ECBase::ListIter it;
    ECBase::ECList* list = &unk60;
    list->FUN_004CD5E0(&it);
    while (it.IsValid()) {
        OC3Ent::Face::FxActor* actor = unk60.GetValueOrDefault(it)->actor;
        actor->MountAnimSet(set, 0);
        list->Advance(&it);
    }
    return true;
}




