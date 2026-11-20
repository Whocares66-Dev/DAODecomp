#include <vector>
#include <string>
class AddInItem {
public:
    std::wstring w00;
    int pad[(0x1d0 - 0x1c)/4];
    AddInItem();
    ~AddInItem();
};
namespace ECBase {
template<class T> class ECDynArray {
public:
    void Clear(bool release);
};
}
// FUNCTION: 0x004A29E0
template<class T> void ECBase::ECDynArray<T>::Clear(bool release)
{
    std::vector<T>& v = *(std::vector<T>*)this;
    if (release) {
        v.erase(v.begin(), v.end());
        std::vector<T> tmp;
        tmp.swap(v);
    } else {
        if (!v.empty()) v.resize(0);
    }
}
template void ECBase::ECDynArray<AddInItem>::Clear(bool);
