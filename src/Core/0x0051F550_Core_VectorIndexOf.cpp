#include <vector>
#include <string>
#include <algorithm>
class Core {
public:
    std::vector<std::wstring> values;
    template<class T> int VectorIndexOf(const T& value);
};
// FUNCTION: 0x0051F550
template<class T> int Core::VectorIndexOf(const T& value) {
    std::vector<std::wstring>::iterator it = std::find(values.begin(), values.end(), value);
    if (it == values.end()) return -1;
    return (int)(it - values.begin());
}
template int Core::VectorIndexOf<std::wstring>(const std::wstring&);
