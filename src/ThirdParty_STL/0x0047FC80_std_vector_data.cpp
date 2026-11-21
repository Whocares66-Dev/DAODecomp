#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* data();
};
}
// FUNCTION: 0x0047FC80 ECBase::ECDynArray<char>::data
char* ECBase::ECDynArray<char>::data()
{
    if (!empty()) return &*begin();
    return 0;
}
