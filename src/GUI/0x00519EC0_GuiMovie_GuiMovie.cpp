void __cdecl operator_delete(void* p);

namespace std {
class wstring {
    int pad[7];
public:
    wstring();
    ~wstring();
};
template<class T> class vector {
    int pad[4];
public:
    void _Tidy() throw();
    ~vector();
};
template<> class vector<void*> {
    int pad[4];
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
template<class K, class V> class _Tree {
public:
    int pad0;
    void* head;
    unsigned int size;
    void erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
};
template<class K, class V> class map : public _Tree<K, V> {
public:
    ~map() {
        void* node = this->head;
        void* first = *(void**)node;
        int it[2];
        this->erase(it, this, first, this, node);
        void* p = this->head;
        operator_delete(p);
        this->head = 0;
        this->size = 0;
    }
};
}

namespace stdext {
template<class K, class V> class hash_map {
    int pad[0x48 / 4];
public:
    ~hash_map();
};
}

namespace General {
class SafePointer {
public:
    void* Assign(void* target);
};
}

namespace Multithreading {
template<class T> class SynchSafePointer : public General::SafePointer {
public:
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class MovieView {
public:
    int pad0[2];
    void (__thiscall **cb)(void* self);
};

struct Ptr {
    MovieView* p;
    ~Ptr() { if (p) ((void (__fastcall*)(void*, int))p->cb[1])(p, 0); }
};

class GuiMovie {
public:
    std::wstring name;
    Ptr movieView;
    char pad0[0x3c - 0x20];
    stdext::hash_map<std::wstring, void*> objects;
    std::map<unsigned int, void*> observersById;
    char pad1[0x9c - 0x84 - sizeof(std::map<unsigned int, void*>)];
    Multithreading::SynchSafePointer<int> sp9C;
    char pad2[0xa4 - 0x9c - sizeof(Multithreading::SynchSafePointer<int>)];
    std::vector<void*> pendingTokenIds;
    std::vector<std::wstring> pendingTokenValues;
    std::vector<void*> vec_C4;
    std::vector<void*> vec_D4;
    std::wstring cursorName;
    ~GuiMovie();
};

// FUNCTION: 0x00519EC0
GuiMovie::~GuiMovie() {
    sp9C.Assign(0);
}
