#include <vector>
namespace std {
inline bool operator==(const pair<unsigned int, unsigned int>& a, const pair<unsigned int, unsigned int>& b) { return a.second == b.second && a.first == b.first; }
}
#include <algorithm>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
 int IndexOf(T* value);
};
}
// FUNCTION: 0x0062B140
int ECBase::ECDynArray<std::pair<unsigned int, unsigned int> >::IndexOf(std::pair<unsigned int, unsigned int>* value) {
 std::vector<std::pair<unsigned int, unsigned int> >::iterator it = std::find(begin(), end(), *value);
 if (it == end()) return -1;
 return it - begin();
}
