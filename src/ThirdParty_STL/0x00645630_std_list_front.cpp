namespace std {
struct wstring { int data[7]; };
template<class T> struct _Tree_iterator {};
template<class I, class B> struct pair { int data[3]; pair(); };
template<class T> struct list { T& front(); };
}
namespace ECBase {
template<class T> class ECList {
public:
    typedef std::pair<std::_Tree_iterator<T>, bool> iterator;
    T& front(iterator& out);
};
}
// FUNCTION: 0x00645630 std::list<std::wstring>::front
template<class T> T& std::list<T>::front() {
    pair<_Tree_iterator<T>, bool> iterator;
    return reinterpret_cast<ECBase::ECList<T>*>(this)->front(iterator);
}
template std::wstring& std::list<std::wstring>::front();
