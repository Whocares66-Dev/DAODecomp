struct GFxMovieDef;
template<class T> struct GPtr {
    T* p;
};

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};

template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b);
    ~pair();
};

struct InsertResult {
    void* tree;
    void* node;
    bool second;
};

template<class K, class V> struct map {
    int unk0;
    void* head;
    unsigned size;
    InsertResult insert(const pair<const K, V>& kv);
};
}

struct MovieDefHolder {
    std::map<std::wstring, GPtr<GFxMovieDef> > map;
    bool Insert(const std::wstring& key, const GPtr<GFxMovieDef>& value);
};

// FUNCTION: 0x005143E0
bool MovieDefHolder::Insert(const std::wstring& key, const GPtr<GFxMovieDef>& value)
{
    return map.insert(std::pair<const std::wstring, GPtr<GFxMovieDef> >(key, value)).second;
}
