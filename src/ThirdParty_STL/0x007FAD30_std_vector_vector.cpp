struct Alloc { int unk0; };
struct Guard { Guard() {} ~Guard(); };

namespace FilteredGroupedItemView {
struct Entry { virtual void vf() {} int data[33]; Entry(); };
}

namespace std {
template<class T> class vector : public Alloc {
public:
    vector(unsigned int n);
    void resize(unsigned int n, T value);
    T* first; T* last; T* end;
    Guard guard;
};
template<class T> vector<T>::vector(unsigned int n) : first(0), last(0), end(0) {
    if (n > 0) resize(n, T());
}
}

// FUNCTION: 0x007FAD30 std::vector<FilteredGroupedItemView::Entry>::vector
template class std::vector<FilteredGroupedItemView::Entry>;
