#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}
// FUNCTION: 0x00A2BA50
void ECBase::ECDynArray<unsigned char>::Clear(bool release)
{
    if (release) {
        clear();
        std::vector<unsigned char>().swap(*this);
    } else if (!empty()) {
        resize(0);
    }
}
