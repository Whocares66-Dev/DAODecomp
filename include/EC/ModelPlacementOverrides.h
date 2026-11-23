#pragma once
#include "Math/VectorUA4f.h"

namespace std {
template<class T> struct allocator { allocator() {} };
}

namespace std {
template<class T> struct less {};
}

namespace std {
template<class K, class V> struct pair { K first; V second; };
}

namespace std {
template<class T> struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buynode();
    list() { head = _Buynode(); size = 0; }
    ~list();
    struct iterator { list* container; void* node; };
};
}

namespace std {
template<class T> struct vector {
    int unk0[4];
    void _Construct_n(unsigned int n, const T& value);
};
}

namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk[7];

};
}

namespace stdext {
template<class T> struct hash_compare { std::less<T> comp; hash_compare() : comp() {} };
}

namespace stdext {
template<class K, class V>
struct hash_map {
    int unk0;
    std::list<std::pair<const K, V> > unk4;
    std::vector<typename std::list<std::pair<const K, V> >::iterator> unk10;
    int unk20;
    int unk24;
    hash_map(const hash_compare<K>& a, const std::allocator<std::pair<const K, V> >& b);
    hash_map(const hash_map& other);
    void* hash_map_copy(void* other);
    ~hash_map();
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ModelPlacementOverrides(Math::VectorUA4f v);
    ModelPlacementOverrides(const ModelPlacementOverrides& other);
    stdext::hash_map<unsigned int, std::wstring> parameters;  // +0x0 own, 1 files [width from tsv]; also: stdext::hash_map<unsigned int, std::wstring> map (own, 1 files), stdext::hash_map<?,?> parameters (structs.csv, 1 files)
    std::wstring name;  // +0x28 own, 2 files
    struct VectorStorage {
        __declspec(align(4)) unsigned char bytes[sizeof(Math::VectorUA4f)];
        VectorStorage() {}
        explicit VectorStorage(const void* src) {
            reinterpret_cast<Math::VectorUA4f*>(bytes)->VectorUA4f::VectorUA4f(src);
        }
    } value;  // +0x44 own, 1 files [width from tsv]
};
}

