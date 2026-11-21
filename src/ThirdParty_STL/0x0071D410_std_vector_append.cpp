struct Count { unsigned n; __forceinline Count(unsigned v) : n(v) {} __forceinline unsigned Add(unsigned b) { n += b; return n; } };
#include <vector>
template<> void std::vector<unsigned int>::reserve(size_type);
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void append(const ECDynArray& other);
};
}
// FUNCTION: 0x0071D410
void ECBase::ECDynArray<unsigned int>::append(const ECDynArray& other)
{
    Count a(size()); unsigned b = other.size(); reserve(a.Add(b));
    insert(end(), other.begin(), other.end());
}
