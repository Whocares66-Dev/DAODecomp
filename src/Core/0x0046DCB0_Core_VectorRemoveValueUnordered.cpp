#include <vector>
#include <algorithm>
class Core {
public:
 template<class T> void VectorRemoveValueUnordered(const T& value);
};
// FUNCTION: 0x0046DCB0
template<class T> void Core::VectorRemoveValueUnordered(const T& value) {
 std::vector<T>& v = *(std::vector<T>*)this;
 typename std::vector<T>::iterator it = std::find(v.begin(), v.end(), value);
 if (it != v.end()) {
  *it = v.back();
  v.resize(v.size()-1, 0);
 }
}
template void Core::VectorRemoveValueUnordered<unsigned int>(const unsigned int&);
