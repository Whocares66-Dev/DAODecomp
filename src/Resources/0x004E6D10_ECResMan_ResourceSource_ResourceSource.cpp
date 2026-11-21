#include <new>
#include "Multithreading/Mutex.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

class Resource {
public:
    ~Resource();
};

namespace std {
class wstring {
public:
    ~wstring();
    int pad[7];
};

template<class T> class vector {
public:
    ~vector();
    int pad[4];
};

class _Container_base {
};

class _Iterator_base {
public:
    __forceinline _Iterator_base() : _Mycont(0) {}
    const _Container_base* _Mycont;
};

template<class T> class list : public _Container_base {
public:
    struct _Node {
        _Node* _Next;
        _Node* _Prev;
        T _Myval;
    };
    class const_iterator : public _Iterator_base {
    public:
        const_iterator() : _Ptr(0) {}
        const_iterator(_Node* p, const list* l) : _Ptr(p) {
            if (!l)
                _invalid_parameter_noinfo();
            this->_Mycont = l;
        }
        const T& operator*() const {
            if (!this->_Mycont)
                _invalid_parameter_noinfo();
            if (_Ptr == static_cast<const list*>(this->_Mycont)->_Myhead)
                _invalid_parameter_noinfo();
            return _Ptr->_Myval;
        }
        const T* operator->() const { return &**this; }
        const_iterator& operator++() {
            if (!this->_Mycont)
                _invalid_parameter_noinfo();
            if (_Ptr == static_cast<const list*>(this->_Mycont)->_Myhead)
                _invalid_parameter_noinfo();
            _Ptr = _Ptr->_Next;
            return *this;
        }
        bool operator==(const const_iterator& r) const {
            if (!this->_Mycont || this->_Mycont != r._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == r._Ptr;
        }
        _Node* _Ptr;
    };
    class iterator : public const_iterator {
    public:
        iterator() {}
        iterator(_Node* p, const list* l) : const_iterator(p, l) {}
        T& operator*() const { return const_cast<T&>(const_iterator::operator*()); }
        T* operator->() const { return &**this; }
        iterator& operator++() {
            const_iterator::operator++();
            return *this;
        }
    };
    static __forceinline _Node*& _Nextnode(_Node* p) { return p->_Next; }
    __forceinline iterator begin() { return iterator(_Nextnode(_Myhead), this); }
    __forceinline iterator end() { return iterator(_Myhead, this); }
    __forceinline bool empty() const { return _Mysize == 0; }
    void _Tidy() throw();
    int _Alval;
    _Node* _Myhead;
    unsigned _Mysize;
};

template<class A, class B> struct pair {
    A first;
    B second;
    pair() : first(), second() {}
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    typedef std::list<std::pair<const K, V> > _Mylist;
    typedef typename _Mylist::iterator iterator;
    void clear();
    __forceinline iterator begin() { return _List.begin(); }
    __forceinline iterator end() { return _List.end(); }
    __forceinline bool empty() const { return _List.empty(); }
    __forceinline ~hash_map() throw() {
        if (first) operator delete(first);
        first = 0;
        last = 0;
        end_ = 0;
        _List._Tidy();
    }
    int comp;
    _Mylist _List;           // +4
    int vproxy;              // +0x10
    void* first;             // +0x14
    void* last;
    void* end_;
    int pad[2];
};
}

namespace ECResMan {
class ResMan {
public:
    void NoOp_4(int key);
};

ResMan* __cdecl Manager();

class ResourceMap : public stdext::hash_map<int, Resource*> {
public:
    typedef std::pair<iterator, bool> Position;
    __forceinline Position FirstPosition() {
        Position p;
        if (!empty()) {
            p.first = begin();
            p.second = true;
        }
        return p;
    }
    __forceinline const int& Key(const Position& p) {
        return p.second ? p.first->first : unk28;
    }
    __forceinline Resource* const& Value(const Position& p) {
        return p.second ? p.first->second : unk2C;
    }
    __forceinline void Next(Position& p) {
        if (p.second) {
            ++p.first;
            if (p.first == end())
                p.second = false;
        }
    }
    int unk28;
    Resource* unk2C;
};

class ResourceSource {
public:
    virtual ~ResourceSource();
    virtual bool RequestRead(Resource* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;

    std::wstring name;                       // +0x04
    ResourceMap map;                         // +0x20
    std::vector<std::wstring> list;          // +0x50
    int priority;
    int refCount;
    bool closed;
    bool open;
    unsigned char flag6a;
    Multithreading::Mutex mutex;             // +0x6C
};
}

// FUNCTION: 0x004E6D10
ECResMan::ResourceSource::~ResourceSource() {
    ResMan* mgr = Manager();
    ResourceMap::Position pos = map.FirstPosition();
    while (pos.second) {
        int key = map.Key(pos);
        mgr->NoOp_4(key);
        delete map.Value(pos);
        map.Next(pos);
    }
    map.clear();
}
