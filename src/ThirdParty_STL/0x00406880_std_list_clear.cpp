namespace ECMemory {
void operator_delete(void* p);
}

namespace std {
struct wstring {
    int pad[7];
    ~wstring();
};

template<class A, class B> struct pair {
    B second;
    A first;
};

template<class T> class list {
public:
    struct _Node {
        _Node* _Next;
        _Node* _Prev;
        T _Myval;
    };
    // FUNCTION: 0x00406880 std::list<std::pair<unsigned int,std::wstring>>::clear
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

