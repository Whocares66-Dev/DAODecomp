namespace std {
struct wstring { int data[7]; };
template<class T> struct _Tree_iterator {};
template<class I, class B> struct pair { int data[3]; pair(); };
template<class T> struct list {
    void* unk0; void* head; int size;
    __declspec(noinline) T& front(pair<_Tree_iterator<T>, bool>* iterator) { return *reinterpret_cast<T*>(iterator); }
    T& front() {
        pair<_Tree_iterator<T>, bool> iterator;
        return front(&iterator);
    }
};
}
// FUNCTION: 0x00645630 std::list<std::wstring>::front
std::wstring& std::list<std::wstring>::front() { pair<std::_Tree_iterator<std::wstring>, bool> iterator; return front(&iterator); }
template class std::list<std::wstring>;
