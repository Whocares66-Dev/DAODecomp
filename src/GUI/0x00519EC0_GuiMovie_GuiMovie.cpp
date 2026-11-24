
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
        ::operator delete(p);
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

#include "Multithreading/SynchSafePointer.h"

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
    Multithreading::SynchSafePointer<void> sp9C;  // +0x9C, 8 bytes
    std::vector<void*> pendingTokenIds;
    std::vector<std::wstring> pendingTokenValues;
    std::vector<void*> vec_C4;
    std::vector<void*> vec_D4;
    std::wstring cursorName;
    ~GuiMovie();
};

// FUNCTION: 0x00519EC0
GuiMovie::~GuiMovie() {
    sp9C = (void*)0;
}
