// Stand-in STL for the game's std::list<std::pair<unsigned int,std::wstring>>. The game's
// std::wstring destructor is an out-of-line function (0x004C0DB0), so it is declared here
// without a body, and the list's clear() is written as the loop the original shows.
namespace ECMemory {
void operator_delete(void* p);
}

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};

template<class A, class B> struct pair {
    A first;
    B second;
};

template<class T> class list {
public:
    struct _Node {
        _Node* _Next;
        _Node* _Prev;
        T _Myval;
    };
    // FUNCTION: 0x005CAAB0 std::list<std::pair<unsigned int,std::wstring>>::clear
    void clear() {
        _Node* p = _Myhead->_Next;
        _Myhead->_Next = _Myhead;
        _Myhead->_Prev = _Myhead;
        _Mysize = 0;
        if (p != _Myhead) {
            do {
                _Node* next = p->_Next;
                p->_Myval.second.~wstring();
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

template class std::list<std::pair<unsigned int, std::wstring> >;
