namespace std {
template<class T> struct allocator { allocator() {} };
template<class T> struct less {};
template<class K, class V> struct pair { K first; V second; };
template<class T> struct list {
    void* unk0;
    void* head;
    int size;
    void* _Buynode();
    list() { head = _Buynode(); size = 0; }
    ~list();
    struct iterator { list* container; void* node; };
};
template<class T> struct vector {
    int unk0[4];
    void _Construct_n(unsigned int n, const T& value);
};
struct wstring {
    wstring();
    ~wstring();
    int unk[7];
};
}

namespace stdext {
template<class T> struct hash_compare { std::less<T> comp; hash_compare() : comp() {} };

template<class K, class V>
struct hash_map {
    int unk0;
    std::list<std::pair<const K, V> > unk4;
    std::vector<typename std::list<std::pair<const K, V> >::iterator> unk10;
    int unk20;
    int unk24;
    hash_map(const hash_compare<K>& a, const std::allocator<std::pair<const K, V> >& b);
    ~hash_map();
};
}

namespace stdext {
template<class K, class V>
hash_map<K, V>::hash_map(const hash_compare<K>& a, const std::allocator<std::pair<const K, V> >& b) {
    typename std::list<std::pair<const K, V> >::iterator c;
    c.node = unk4.head;
    c.container = &unk4;
    unk10._Construct_n(9, c);
    unk20 = 1;
    unk24 = 1;
}
}
namespace Math {
struct VectorUA4f {
    VectorUA4f(const void* src);
    float v[4];
};
}

namespace EC {
class ModelPlacementOverrides {
public:
    ModelPlacementOverrides(Math::VectorUA4f v);
    stdext::hash_map<unsigned int, std::wstring> parameters;
    std::wstring name;
    Math::VectorUA4f value;
};

// FUNCTION: 0x0054E770
ModelPlacementOverrides::ModelPlacementOverrides(Math::VectorUA4f v)
    : parameters(stdext::hash_compare<unsigned int>(), std::allocator<std::pair<const unsigned int, std::wstring> >()), value(&v) {
}
}
