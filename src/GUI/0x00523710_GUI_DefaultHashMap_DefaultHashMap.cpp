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

namespace GUI {
struct AtlasEntry;
struct AtlasKey {
    int index;
    float x, y, w, h;
};
template<class K, class V>
class DefaultHashMap {
public:
    DefaultHashMap(AtlasKey k);
    typedef stdext::hash_map<K, V> Map;
    Map map0;
    std::wstring name28;
    AtlasKey entry;
};
}

// FUNCTION: 0x00523710
GUI::DefaultHashMap<std::wstring, GUI::AtlasEntry>::DefaultHashMap(AtlasKey k)
    : map0(Map::key_compare(), Map::allocator_type())
{
    entry = k;
}
