#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    int pad0[7];
    wstring();
    wstring(const wstring&);
    ~wstring();
    wstring& operator=(const wstring&);
};
}

namespace Multithreading {

struct ScopedLock {
    int pad[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}


void __cdecl _invalid_parameter_noinfo();
namespace std {
struct _Container_base {};
struct _Iterator_base {
    const _Container_base* _Mycont;
    __forceinline _Iterator_base() : _Mycont(0) {}
};
template<class T> struct list : _Container_base {
    int unk0;
    void* head;
    int size;
    struct const_iterator : _Iterator_base {
        void* node;
        __forceinline const_iterator() : node(0) {}
        __forceinline const_iterator(void* n, const list* owner) : node(n) {
            if (!owner) _invalid_parameter_noinfo();
            __assume(owner != 0);
            _Mycont = owner;
        }
        __forceinline bool operator==(const const_iterator& other) const {
            if (_Mycont == 0 || _Mycont != other._Mycont) _invalid_parameter_noinfo();
            __assume(_Mycont != 0 && _Mycont == other._Mycont);
            return node == other.node;
        }
        __forceinline bool operator!=(const const_iterator& other) const { return !(*this == other); }
    };
    struct iterator : const_iterator {
        __forceinline iterator() {}
        __forceinline iterator(void* n, const list* owner) : const_iterator(n, owner) {}
    };
    __forceinline iterator end() { return iterator(head, this); }
    __forceinline bool empty() const { return size == 0; }
};
}
namespace stdext {
template<class K, class V> struct hash_map {
    int unk0;
    std::list<V> values;
    typedef typename std::list<V>::iterator iterator;
    iterator lower_bound(const K& key);
    __forceinline iterator find(const K& key) { return lower_bound(key); }
    __forceinline iterator end() { return values.end(); }
    __forceinline bool empty() const { return values.empty(); }
    V* operator[](void* key);
};
}

namespace Graphics {
struct MaterialParameterNames : stdext::hash_map<std::wstring, unsigned int> {
    int pad1[14];
    stdext::hash_map<unsigned int, std::wstring> ids;
    static unsigned int s_nextId;
    static Multithreading::Mutex s_mutex;
    unsigned int GetOrAddId(std::wstring& name);
};
}

// FUNCTION: 0x00506D40
unsigned int Graphics::MaterialParameterNames::GetOrAddId(std::wstring& name)
{
    Multithreading::ScopedLock lock(&s_mutex, false);
    lock.Lock(-1);
    if (!empty() && find(name) != end())
        return *operator[](&name);
    unsigned int* slot = operator[](&name);
    *slot = s_nextId;
    ids.operator[](&s_nextId)->operator=(name);
    unsigned int result = s_nextId++;
    return result;
}
