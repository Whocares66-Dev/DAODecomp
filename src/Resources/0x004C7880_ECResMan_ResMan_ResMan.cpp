namespace std {
struct wstring {
    wstring();
    ~wstring();
    int unk[7];
};
template<class A1, class A2, class R> struct binary_function {
};
template<class T> struct less : public binary_function<T, T, bool> {
    bool operator()(const T& l, const T& r) const;
};
template<class T> struct allocator {
    allocator() throw() {}
    allocator(const allocator&) throw() {}
    template<class O> allocator(const allocator<O>&) throw() {}
};
template<class A, class B> struct pair {
    A first;
    B second;
};
template<class T> struct list {
    list(unsigned int a);
    ~list();
    int unk[4];
};
struct _Tree {
    struct Node { Node* left; Node* parent; Node* right; char pad[9]; char isNil; };
    _Tree() {
        Node* h = (Node*)_Buynode();
        head = h;
        h->isNil = 1;
        head->parent = head;
        head->left = head;
        head->right = head;
        size = 0;
        unk1[1] = 0;
    }
    ~_Tree();
    void* _Buynode();
    int unk0;
    Node* head;
    unsigned size;
    int unk1[2];
};
template<class T> struct vector {
    vector(unsigned int count);
    ~vector();
    int unk[4];
};
}

namespace stdext {
template<class K, class Pr = std::less<K> >
class hash_compare {
public:
    enum { bucket_size = 4, min_buckets = 8 };
    hash_compare() : comp() {}
    hash_compare(Pr pred) : comp(pred) {}
protected:
    Pr comp;
};

template<class K, class V>
class hash_map {
public:
    typedef hash_compare<K> key_compare;
    typedef std::allocator<std::pair<const K, V> > allocator_type;
    __declspec(noinline) hash_map(const key_compare& tr, const allocator_type& al) { Init(); }
    void Init();
    ~hash_map();
    int unk[10];
};
}

template<class T> struct StringMap {
    StringMap(unsigned int comparator);
    ~StringMap();
    int unk[10];
};

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int unk[8];
};
}

namespace ECResMan {
struct RimParams {
    unsigned int a, b, c, d;
    bool e;
    RimParams() : e(false) {}
};
class RimMap {
public:
    RimMap(RimParams p);
    ~RimMap() {}
    typedef stdext::hash_map<std::wstring, int> Map;
    Map map0;
    std::wstring name28;
    RimParams params;
};

class ResMan {
public:
    ResMan();
private:
    void* sourceListHead;                          // +0
    std::list<int> sourceList;                     // +4
    StringMap<int> typeMap;                        // +0x14
    char pad5c[0x20];                              // +0x3c
    Multithreading::Mutex lockMutex;               // +0x5c
    std::_Tree tree;                               // +0x7c
    RimMap rimMap;                                 // +0x90
    Multithreading::Mutex rimMutex;                // +0xe8
    int rimFlag;                                   // +0x108
    Multithreading::Mutex mutex2;                  // +0x10c
    std::vector<int> vec;                          // +0x12c
};
}

// FUNCTION: 0x004C7880
ECResMan::ResMan::ResMan()
    : sourceListHead(0), sourceList(0), typeMap(0), lockMutex(true, 0), tree(), rimMap(ECResMan::RimParams()),
      rimMutex(true, 0), rimFlag(0), mutex2(true, 0), vec(0)
{
}
