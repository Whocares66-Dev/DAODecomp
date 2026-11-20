namespace FilteredGroupedItemView { struct Entry { int data[34]; }; }
namespace std {
template<class T> class vector {
public:
    virtual void* Back();
    virtual void* operator=(void*);
    virtual void ECDynArray();
    virtual ~vector();
    T* first; T* last; T* _Myend;
    void reserve(unsigned int n);
    void _Reserve(unsigned int n);
};
template<class T> void vector<T>::_Reserve(unsigned int n) {
    int count;
    if (first == 0) count = 0;
    else count = ((char*)last - (char*)first) / (int)sizeof(T);
    if (n > (unsigned int)count) reserve(n);
}
}
// FUNCTION: 0x007FA640 std::vector<FilteredGroupedItemView::Entry>::_Reserve
template void std::vector<FilteredGroupedItemView::Entry>::_Reserve(unsigned int);

