#include <vector>
#include <algorithm>
class Core {
public:

 std::vector<unsigned int> values;
 template<class T> int VectorIndexOf(T* value);
};
// FUNCTION: 0x0063C4B0
template<class T> int Core::VectorIndexOf(T* value) {
 std::vector<unsigned int>::iterator it = std::find(values.begin(), values.end(), *value);
 if (it == values.end()) return -1;
 return it - values.begin();
}
template int Core::VectorIndexOf<unsigned int>(unsigned int*);
