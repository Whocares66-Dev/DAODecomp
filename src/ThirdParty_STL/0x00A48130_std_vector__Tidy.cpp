#include <vector>
struct Elem12 {
    int d[3];
    Elem12() {}
    Elem12(const Elem12& o) { d[0]=o.d[0]; d[1]=o.d[1]; d[2]=o.d[2]; }
    bool operator==(const Elem12& o) const { return d[0] == o.d[0]; }
    bool operator<(const Elem12& o) const { return d[0] < o.d[0]; }
};
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool freeBuffer);
};
// Releases all elements and optionally exchanges the allocation with an empty vector.
// FUNCTION: 0x00A48130
 template<class T> void ECDynArray<T>::Clear(bool freeBuffer) {
    if (freeBuffer) {
        clear();
        std::vector<T>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
template class ECDynArray<Elem12>;
}
