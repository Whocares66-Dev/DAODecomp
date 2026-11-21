#include <vector>
struct OnlineRec48 { int data[18]; };
namespace ECBase {
template<class T> class ECDynArray {
public:
    std::vector<T> data;
    void RemoveAt(unsigned int index);
};
}
// FUNCTION: 0x00492B80
void ECBase::ECDynArray<OnlineRec48>::RemoveAt(unsigned int index) {
    if (*(T**)((char*)&data + 4) != 0 && index < data.size())
        data.erase(data.begin() + index, data.begin() + index + 1);
}

