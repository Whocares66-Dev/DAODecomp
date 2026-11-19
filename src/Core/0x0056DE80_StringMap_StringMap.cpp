namespace ECMemory {
void __cdecl operator_delete(void* p);
}

namespace std {
struct wstring {
    int pad[7];
    wstring();
    ~wstring();
};
template<class T> class vector {
public:
    int pad[6];
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
template<class T> class list {
public:
    int pad0;
    void* listHead;
    int pad1[2];
    void clear();
};
template<class A, class B> struct pair { A first; B second; };
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    int pad0;
    std::list<std::pair<std::wstring, std::vector<int> > > listStand;
    void* bucketFirst;
    void* bucketLast;
    void* bucketEnd;
    int pad1[2];
    ~hash_map() {
        void* p = bucketFirst;
        if (p != 0) {
            ECMemory::operator_delete(p);
        }
        bucketFirst = 0;
        bucketLast = 0;
        bucketEnd = 0;
        std::list<std::pair<std::wstring, std::vector<int> > >* l = &listStand;
        l->clear();
        ECMemory::operator_delete(l->listHead);
        l->listHead = 0;
    }
};
}

namespace Math {
struct Vector4f { float x, y, z, w; };
}

struct StringMap {
    stdext::hash_map<std::wstring, std::vector<Math::Vector4f> > map;
    std::wstring name;
    std::vector<Math::Vector4f> defaultValue;
    ~StringMap();
};

// FUNCTION: 0x0056DE80
StringMap::~StringMap() {
}
