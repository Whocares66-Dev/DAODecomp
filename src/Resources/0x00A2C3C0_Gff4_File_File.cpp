namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void push_back(const T& v);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
template<class T> class allocator {
public:
    allocator() throw() {}
};
template<class A1, class A2, class R> struct binary_function {
};
template<class T> struct less : public binary_function<T, T, bool> {
};
}

namespace stdext {
template<class K, class C> class hash_compare {
public:
    hash_compare() : comp() {}
    C comp;
};
template<class K, class V> class hash_map {
public:
    typedef hash_compare<K, std::less<K> > key_compare;
    typedef std::allocator<V> allocator_type;
    __declspec(noinline) hash_map(const key_compare& traits, const allocator_type& al) { Init(); }
    void Init();
    ~hash_map();
    int pad[10];
};
}

class NamedWStringMap {
public:
    NamedWStringMap(void* param_1);
    ~NamedWStringMap();
    int pad[8];
};

namespace Gff4 {
struct Template {
    int a, b, c, d;
};

typedef stdext::hash_map<unsigned int, unsigned int> UIntMap;

struct HashWrap {
    UIntMap h;
    int unk28;
    int unk2c;
    HashWrap() : h(UIntMap::key_compare(), UIntMap::allocator_type()), unk28(0), unk2c(0) {}
};

class File {
public:
    File(unsigned int platform, unsigned int fileType);
    struct {
        int m0, m1, m2, m3, m4, m5, m6;
    } head;
    std::vector<Gff4::Template> templates;
    std::vector<unsigned char> bytes2c;
    int unk3c;
    HashWrap hashes;
    std::vector<unsigned char> bytes70;
    NamedWStringMap names80;
};
}

// FUNCTION: 0x00A2C3C0
Gff4::File::File(unsigned int platform, unsigned int fileType)
    : head(), templates(0), bytes2c(0), hashes(), bytes70(0), names80(0)
{
    head.m0 = 0x20464647;
    head.m1 = 0x302e3456;
    head.m3 = platform;
    head.m4 = fileType;
    Gff4::Template value = Gff4::Template();
    std::vector<void*> tmp(0);
    value.d = -1;
    templates.push_back(value);
    unk3c = 1;
}
