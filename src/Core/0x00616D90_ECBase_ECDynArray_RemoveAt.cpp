#include <vector>
#include <string>
namespace ECBase {
template<class T> class ECDynArray {
public:
    std::vector<T> values;
    void RemoveAt(unsigned int index);
};
}
// FUNCTION: 0x00616D90
void ECBase::ECDynArray<std::wstring>::RemoveAt(unsigned int index) {
    if (*(void**)((char*)&values + 4) != 0 && index < values.size())
        values.erase(values.begin() + index, values.begin() + index + 1);
}

