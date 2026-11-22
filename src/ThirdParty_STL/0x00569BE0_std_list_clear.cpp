#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace ECMemory {
void operator_delete(void* p);
}

inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

struct MemoryFootprint : Graphics::IMemoryFootprint {
    virtual void GetMemoryFootprint(int*, int*) {}
};

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};

template<class T> class list {
public:
    struct _Node {
        _Node* _Next;
        _Node* _Prev;
        T _Myval;
    };
    // FUNCTION: 0x00569BE0 std::list<?>::clear
    void clear() {
        _Node* p = _Myhead->_Next;
        _Myhead->_Next = _Myhead;
        _Myhead->_Prev = _Myhead;
        _Mysize = 0;
        if (p != _Myhead) {
            do {
                _Node* next = p->_Next;
                p->_Myval.~T();
                ECMemory::operator_delete(p);
                p = next;
            } while (p != _Myhead);
        }
    }
    int unk0;
    _Node* _Myhead;
    unsigned _Mysize;
};
}

struct Elem {
    std::wstring s;
    MemoryFootprint f;
};

template class std::list<Elem>;
