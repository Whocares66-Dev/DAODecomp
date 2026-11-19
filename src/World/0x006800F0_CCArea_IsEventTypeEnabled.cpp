namespace std {
struct bidirectional_iterator_tag {};
template<class T> struct _Tree_const_iterator { void* cont; void* node; };
template<class A, class B> struct pair { A first; B second; };
template<class K, class V> struct _Tree {
    typedef _Tree_const_iterator<K> const_iterator;
    pair<const_iterator, const_iterator> equal_range(const K& key);
};
template<class It, class D> void _Distance(It first, It last, D& n, bidirectional_iterator_tag);
}

class CCArea {
public:
    int pad0[0x3A8 / 4];
    std::_Tree<int, int> disabledEvents;
    bool IsEventTypeEnabled(int eventType);
};

// FUNCTION: 0x006800F0
bool CCArea::IsEventTypeEnabled(int eventType)
{
    std::pair<std::_Tree<int, int>::const_iterator, std::_Tree<int, int>::const_iterator> p = disabledEvents.equal_range(eventType);
    unsigned int& n = *(unsigned int*)&eventType;
    n = 0;
    std::bidirectional_iterator_tag t;
    std::_Distance(p.first, p.second, n, t);
    return n == 0;
}
