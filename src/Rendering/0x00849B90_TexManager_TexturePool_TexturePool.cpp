namespace std {
template<class T> struct vector {
    vector(int alloc = 0);
    void reserve(unsigned n);
    ~vector();
    int pad[4];
};
template<class A, class B> struct pair { A first; B second; };
template<> struct vector<pair<int,int> > {
    vector(int alloc = 0);
    vector(const vector<pair<int,int> >& right);
    int pad[4];
};
template<class K, class V> struct map {
    map(vector<pair<int,int> > v);
    ~map();
    int pad[12];
};
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive = true, int unused = 0);
    ~Mutex();
    int pad[8];
};
}

namespace TexManager {
class TextureShape;
class PoolEntry;
class TexturePool {
public:
    struct Spec { int pad[4]; };
    TexturePool();
    bool Initialize(int arg);

    std::vector<Spec> specs;
    int unk10;
    std::map<TextureShape, std::vector<PoolEntry> > shapes;
    Multithreading::Mutex mutex;
    int unk64;
    int pooledBytes;
    int freeCount;
};
}

// FUNCTION: 0x00849B90
TexManager::TexturePool::TexturePool()
    : specs(0), unk10(0), shapes(std::vector<std::pair<int,int> >(0)), mutex(true, 0)
{
    unk64 = 0;
    pooledBytes = 0;
    freeCount = 0;
    specs.reserve(0x20);
    std::wstring s(L"");
    Initialize((int)&s);
}
