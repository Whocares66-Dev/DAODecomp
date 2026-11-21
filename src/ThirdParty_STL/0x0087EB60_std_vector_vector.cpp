#include <vector>

// Two-byte character aggregate: the fill temporary is stored as a word, then passed as a dword.
struct Elem2 { unsigned short character; };
template<> void std::vector<Elem2>::resize(unsigned int, Elem2);
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public: ECDynArray(unsigned int n) { if (n > 0) resize(n, T()); }
};
}
// FUNCTION: 0x0087EB60 ECBase::ECDynArray<Elem2>::ECDynArray
template class ECBase::ECDynArray<Elem2>;

