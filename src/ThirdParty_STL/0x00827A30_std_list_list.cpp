// Candidate for 0x00827A30 std::list<T>::~list. Check: python tools/daocheck.py <this file>
// Stand-in list in the layout the matched files prove (unk0, head, size) plus the buffer at +0xc.
void __cdecl _invalid_parameter_noinfo();
namespace ECMemory { void __cdecl operator_delete(void* p); }
namespace std {
struct _Iterator_base { const void* _Mycont; };
template<class T> class list {
public:
    struct _Node { _Node* _Next; _Node* _Prev; T _Myval; };
    class const_iterator : public _Iterator_base {
    public:
        _Node* _Ptr;
        __forceinline const_iterator() : _Ptr(0) {}
        __forceinline const_iterator(_Node* node, const list* owner) : _Ptr(node) {
            if (!(owner != 0)) _invalid_parameter_noinfo();
            _Mycont = owner;
        }
    };
    typedef const_iterator iterator;
    __forceinline iterator begin() { return iterator(_Myhead->_Next, this); }
    __forceinline iterator end() { return iterator(_Myhead, this); }
    iterator _Erase(iterator first, iterator last);
    int unk0;
    _Node* _Myhead;
    unsigned _Mysize;
    void* buf4;
    // FUNCTION: 0x00827A30 std::list<int>::~list
    ~list() {
        ECMemory::operator_delete(buf4);
        _Erase(begin(), end());
        ECMemory::operator_delete(_Myhead);
        _Myhead = 0;
        _Mysize = 0;
    }
};
}
template class std::list<int>;
