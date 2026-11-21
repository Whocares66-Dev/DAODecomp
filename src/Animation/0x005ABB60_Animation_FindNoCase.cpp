namespace std {
class wstring {
public:
    int unk0;
    wchar_t* ptr;
    int unk1[3];
    unsigned int size;
    unsigned int capacity;
    const wchar_t* c_str() const { return capacity >= 8 ? ptr : (const wchar_t*)&ptr; }
    ~wstring();
};
}

class String {
public:
    std::wstring ToLowerAscii();
};

void __cdecl _invalid_parameter_noinfo();

struct Entry {
    Entry(int a_, int b_) : a(a_), b(b_) {}
    int a;
    int b;
};

struct HashNode {
    HashNode* next;
    HashNode* prev;
    const wchar_t* key;
    Entry value;
};

struct HashList {
    int unk0;
    HashNode* head;
};

struct IterBase {
    IterBase() : cont(0) {}
    HashList* volatile cont;
};

struct ConstIter : IterBase {
    ConstIter() : ptr(0) {}
    HashNode* ptr;
    const HashNode& operator*() const
    {
        { if (!(this->cont != 0)) { _invalid_parameter_noinfo(); } }
        { if (!(ptr != ((HashList*)(this->cont))->head)) { _invalid_parameter_noinfo(); } }
        return *ptr;
    }
};

struct HashIter : ConstIter {
    HashNode& operator*() const { return (HashNode&)**(ConstIter*)this; }
    HashNode* operator->() const { return &**this; }
};

struct FindResult {
    HashIter it;
    bool found;
};

namespace stdext {
template<class K, class V> class hash_map {
public:
    FindResult find(const K& key);
};
}

class Animation {
public:
    Entry FindNoCase(void* key);
};

__forceinline void CheckCont(const HashList* c)
{
    if (c) {
    } else {
        _invalid_parameter_noinfo();
    }
}

// FUNCTION: 0x005ABB60
Entry Animation::FindNoCase(void* key)
{
    const wchar_t* k;
    FindResult res = ((stdext::hash_map<const wchar_t*, Entry>*)this)->find((k = ((String*)key)->ToLowerAscii().c_str(), k));
    if (res.found) {
        HashList* __restrict c = res.it.cont;
        if (!c) _invalid_parameter_noinfo();
        HashNode* n = res.it.ptr;
        if (n == c->head) {
            _invalid_parameter_noinfo();
        }
        return n->value;
    }
    return Entry(0, -1);
}


