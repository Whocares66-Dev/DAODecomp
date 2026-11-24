// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};

template<class A, class B> struct pair {
    A first;
    B second;

    pair() : first(), second() {}
};

struct _Container_base {};

struct _Iterator_base {
    const _Container_base* owner;

    _Iterator_base() : owner(0) {}
};

template<class T> class list : public _Container_base {
public:
    struct node {
        node* next;
        node* prev;
        T value;
    };

    struct iterator : _Iterator_base {
        node* ptr;

        iterator() : ptr(0) {}

        iterator(node* position, const list* container) : ptr(position) {
            if (!container)
                _invalid_parameter_noinfo();
            owner = container;
        }

        T& operator*() const {
            if (!owner)
                _invalid_parameter_noinfo();
            if (ptr == static_cast<const list*>(owner)->head)
                _invalid_parameter_noinfo();
            return ptr->value;
        }

        T* operator->() const {
            return &**this;
        }

        iterator& operator++() {
            if (!owner)
                _invalid_parameter_noinfo();
            if (ptr == static_cast<const list*>(owner)->head)
                _invalid_parameter_noinfo();
            ptr = ptr->next;
            return *this;
        }

        bool operator==(const iterator& other) const {
            if (!(owner && owner == other.owner))
                _invalid_parameter_noinfo();
            return ptr == other.ptr;
        }
    };

    static __forceinline node*& _Nextnode(node* position) {
        return position->next;
    }

    iterator begin() { return iterator(_Nextnode(head), this); }
    iterator end() { return iterator(head, this); }
    bool empty() const { return size == 0; }

    void clear();

    int unk0;
    node* head;
    unsigned size;
};

}
namespace stdext {
template<class L> struct _List_position {
        typedef typename L::iterator iterator;
        iterator pos;

        _List_position(iterator it) : pos(it.ptr, static_cast<const L*>(it.owner)) {}
    };

}
namespace std {
template<> struct vector<wstring> { int pad[4]; ~vector(); };
template<class L> class vector<stdext::_List_position<L> > {
    typedef stdext::_List_position<L> T;
public:
    struct iterator {
        vector* owner;
        T* ptr;

        iterator(T* position, vector* container) {
            if (!(container && container->first <= position && position <= container->last))
                _invalid_parameter_noinfo();
            owner = container;
            ptr = position;
        }
    };

    iterator begin() { return iterator(first, this); }
    iterator end() { return iterator(last, this); }

    iterator erase(iterator first, iterator last);
    void _Insert_n(iterator position, unsigned count, const T& value);

    __forceinline void assign(unsigned count, const T& value) {
        T copy = value;
        iterator stop = end();
        iterator start = begin();
        erase(start, stop);
        _Insert_n(begin(), count, copy);
    }

    int unk0;
    T* first;
    T* last;
    T* capacity;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    typedef std::list<std::pair<const K, V> > list_type;
    typedef typename list_type::iterator iterator;

    int pred;
    list_type list;
    std::vector<_List_position<list_type> > buckets;
    unsigned mask;
    unsigned maxIndex;

    bool empty() const { return list.empty(); }
    iterator begin() { return list.begin(); }
    iterator end() { return list.end(); }

    __forceinline void clear() {
        list.clear();
        buckets.assign(9, list.end());
        mask = 1;
        maxIndex = 1;
    }
};
}

template<class V> class StringMap {
public:
    typedef stdext::hash_map<std::wstring, V> Map;
    typedef std::pair<typename Map::iterator, bool> Position;

    ~StringMap();
    Map map;
    std::wstring defaultName;
    V defaultValue;

    __forceinline Position FirstPosition() {
        Position pos;
        if (!map.empty()) {
            pos.first = map.begin();
            pos.second = true;
        }
        return pos;
    }

    __forceinline V& GetValueOrDefault(const Position& pos) {
        if (pos.second)
            return pos.first->second;
        return defaultValue;
    }

    __forceinline void Next(Position& pos) {
        if (pos.second) {
            ++pos.first;
            if (pos.first == map.end())
                pos.second = false;
        }
    }
};


namespace ECBase {
template<class T> class ECDynArray;
template<> class ECDynArray<std::wstring> : public std::vector<std::wstring> {
public:
    void Clear(bool release);
};
}

namespace GraphicsStructures {
class Morph : public virtual Multithreading::SynchSafePointerList<Morph> {
public:
    class NodeInfo : public Graphics::IMemoryFootprint {
    public:
        virtual ~NodeInfo();
        virtual void GetMemoryFootprint(int*, int*);
        void Release(int releaseGpu);
        int unk4[8];
    };

    virtual ~Morph();
    virtual void GetMemoryFootprint(int*, int*);
    std::wstring name;
    StringMap<NodeInfo> info;
    int manager;
    ECBase::ECDynArray<std::wstring> v90, vA0;
    StringMap<std::pair<Multithreading::SynchSafePointer<void>, StringMap<void*> > > mapB0;
    int unk140; // Retain the proven virtual-base offset with the header pointer type.
};

// FUNCTION: 0x0056EC40
Morph::~Morph() {
    if (manager) {
        StringMap<NodeInfo>::Position pos = info.FirstPosition();
        while (pos.second) {
            info.GetValueOrDefault(pos).Release(manager);
            info.Next(pos);
        }
    }
    v90.Clear(false);
    vA0.Clear(false);
    mapB0.map.clear();
}
}
