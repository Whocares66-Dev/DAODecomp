#include <vector>
#include <algorithm>
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { int pad[0x44/4]; bool operator==(const ClipRecord&) const; };
}
template<class T> class VectorIndexOf {
public:
 std::vector<T> records;
 int IndexOf(const T& record);
};
// FUNCTION: 0x007D3910
template<class T> int VectorIndexOf<T>::IndexOf(const T& record) {
 typename std::vector<T>::iterator it = std::find(records.begin(), records.end(), record);
 if (it == records.end()) return -1;
 return (int)(it - records.begin());
}
template class VectorIndexOf<Actor::ClipRecord>;
} }
