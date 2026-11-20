// Candidate for 0x00406C80 FUN_00406C80. Check: python tools/daocheck.py <this file>

// Stand-ins for the list's layout: the list object sits at +4 of its owner, its head node at +8, its size at +0xc.
struct ListNode { ListNode* _Next; ListNode* _Prev; int _Myval; };

namespace std {
template<class T> struct _List_const_iterator {
    const void* _Mycont;
    ListNode* _Ptr;
    _List_const_iterator(const void* c, ListNode* p) : _Mycont(c), _Ptr(p) {}
};
template<class I1, class I2> bool equal(I1 first1, I1 last1, I2 first2);
}

struct ListVal {
    void* _Myproxy;
    ListNode* _Myhead;
    unsigned _Mysize;
    std::_List_const_iterator<int> begin() const { return std::_List_const_iterator<int>(this, _Myhead->_Next); }
    std::_List_const_iterator<int> end() const { return std::_List_const_iterator<int>(this, _Myhead); }
};
struct ListOwner { int unk0; ListVal list; };

// Returns false when the two lists have the same size and equal elements, true otherwise.
static __forceinline bool listEq(ListOwner* a, ListOwner* b)
{
    return a->list._Mysize == b->list._Mysize
        && std::equal(a->list.begin(), a->list.end(), b->list.begin());
}

// FUNCTION: 0x00406C80
bool FUN_00406C80(ListOwner* a, ListOwner* b)
{
    return !listEq(a, b);
}
