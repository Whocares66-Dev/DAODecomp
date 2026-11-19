namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    int pad[7];
};
template<class T>
class vector {
public:
    vector(unsigned int count);
    ~vector();
    int pad[4];
};
}

namespace stdext {
class _Hash {
public:
    _Hash(const unsigned char* a, const unsigned char* b);
    ~_Hash();
    int pad0[10];
    int unk28;
    int unk2C;
};
}

namespace ECResMan {
class ResourceMap : public stdext::_Hash {
public:
    ResourceMap(const unsigned char& a, const unsigned char& b) : stdext::_Hash(&a, (const unsigned char*)((const char*)&b + (&a == &b ? 0 : 1))) {
        unk28 = 0;
        unk2C = 0;
    }
};
}

namespace Multithreading {
class Mutex {
public:
    Mutex(bool recursive, int unused);
    ~Mutex();
    int pad[1];
};
}

struct Stub {
    void NoOp_4(int x);
};

namespace ECResMan {
class ResourceSource {
public:
    ResourceSource(const std::wstring& n, int prio, unsigned char f);
    virtual ~ResourceSource();
    virtual bool RequestRead(void* resource, unsigned int a, unsigned int b, bool immediate) = 0;
    virtual void* Find(void* name);
    virtual bool Empty(bool a, bool b) = 0;
    virtual bool Add(void* name, unsigned int size) = 0;
    virtual bool ListNames(void* names, void* type, unsigned char loaded, unsigned int unread);
    virtual bool Decrypt(void* bytes, unsigned int size);
    virtual void Close();
    virtual bool GetSortRank() = 0;
    std::wstring name;
    ResourceMap map;
    std::vector<std::wstring> list;
    int priority;
    int unk64;
    bool closed;
    bool open;
    unsigned char flag;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004E6C50
ECResMan::ResourceSource::ResourceSource(const std::wstring& n, int prio, unsigned char f)
    : name(n), map(f, f), list(0), priority(prio),
      unk64(1), closed(false), open(false), flag(f), mutex(true, 0) {
    ((Stub*)&mutex)->NoOp_4(0xb);
}
