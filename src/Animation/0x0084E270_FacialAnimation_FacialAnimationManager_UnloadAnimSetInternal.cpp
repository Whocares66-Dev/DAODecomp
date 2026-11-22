#include "Graphics/IMemoryFootprint.h"

void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    wstring();
    ~wstring();

    int unk0;
    union {
        wchar_t* heap;
        wchar_t local[8];
    } storage;
    unsigned length;
    unsigned capacity;
};

template<class K, class V> struct pair {
    K first;
    V second;
};

template<class T> class list {
public:
    struct _Node {
        _Node* next;
        _Node* prev;
        T value;
    };

    __forceinline static _Node*& NextNode(_Node* p) { return p->next; }

    int unk0;
    _Node* head;
    unsigned size;

    struct iterator {
        const list* owner;
        _Node* node;

        __forceinline iterator() : owner(0), node(0) {}

        __forceinline T& operator*() const {
            if (!owner) _invalid_parameter_noinfo();
            if (node == owner->head) _invalid_parameter_noinfo();
            return node->value;
        }
    };
};
}

class String : public std::wstring {
public:
    std::wstring* ToLowerAscii(std::wstring* out);
};

namespace ECBase {
class ECString : public String {
public:
    bool FUN_004C0F10(const ECString& suffix, unsigned count) const;
    ECString Left(unsigned count);
};
}

namespace OC3Ent { namespace Face {
class FxName {
    void* name;
};

class FxAnimSet {
public:
    virtual void vf00();
    virtual void vf04();
    virtual ~FxAnimSet();
    FxName name;
};

class FxActor {
public:
    bool UnmountAnimSet(const FxName& name, bool stopPlayback, int* removed);
};
}}

namespace stdext {
template<class K, class V> class hash_map {
public:
    typedef std::list<std::pair<const K, V> > List;
    int unk0;
    List data;
    unsigned erase(const K& key);
};
}

template<class T> class StringMap : public stdext::hash_map<std::wstring, T> {
public:
    typedef typename stdext::hash_map<std::wstring, T>::List List;
    struct Iterator : public List::iterator {
        bool valid;
        __forceinline Iterator() : valid(false) {}
    };

    char pad10[0x44 - 0x10];
    T defaultValue;
    T* FindOrDefault(const std::wstring& key);

    __forceinline void GetFirst(Iterator& result) {
        if (!data.size) {
            result.valid = false;
            return;
        }
        typename List::_Node* first = List::NextNode(data.head);
        result.owner = &data;
        result.node = first;
        result.valid = true;
    }

    __forceinline T& GetValueOrDefault(const Iterator& it) {
        if (it.valid) return (*it).second;
        return defaultValue;
    }

    __forceinline void Advance(Iterator& it) {
        if (it.valid) {
            if (!it.owner) _invalid_parameter_noinfo();
            if (it.node == it.owner->head) _invalid_parameter_noinfo();
            it.node = List::NextNode(it.node);

            const List* owner = &data;
            typename List::_Node* end = owner->head;
            if (!it.owner || it.owner != owner) _invalid_parameter_noinfo();
            if (it.node == end) it.valid = false;
        }
    }
};

namespace FacialAnimation {
class FacialAnimationBlueprint {
public:
    int unk0;
    OC3Ent::Face::FxActor* actor;
};

class FacialAnimationManager : public Graphics::IMemoryFootprint {
public:
    unsigned char flag4, flag5;
    char pad6[2];
    StringMap<OC3Ent::Face::FxAnimSet*> unk8;
    char pad50[0x10];
    StringMap<FacialAnimationBlueprint*> unk60;

    static ECBase::ECString s_fxeExtension;
    bool UnloadAnimSetInternal(ECBase::ECString* name);
};
}

// FUNCTION: 0x0084E270
bool FacialAnimation::FacialAnimationManager::UnloadAnimSetInternal(ECBase::ECString* name)
{
    std::wstring lower;
    if (name->FUN_004C0F10(s_fxeExtension, s_fxeExtension.length)) {
        int length = name->length - s_fxeExtension.length;
        name->Left(length).ToLowerAscii(&lower);
    } else {
        name->ToLowerAscii(&lower);
    }

    OC3Ent::Face::FxAnimSet* found = *unk8.FindOrDefault(lower);
    if (!found) return false;
    unk8.erase(lower);

    StringMap<FacialAnimationBlueprint*>::Iterator it;
    unk60.GetFirst(it);
    while (it.valid) {
        OC3Ent::Face::FxActor* actor = unk60.GetValueOrDefault(it)->actor;
        actor->UnmountAnimSet(found->name, true, 0);
        unk60.Advance(it);
    }
    delete found;
    return true;
}
