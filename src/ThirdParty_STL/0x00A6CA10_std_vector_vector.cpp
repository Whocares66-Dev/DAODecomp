#include <vector>
#include <string>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(T* first, unsigned int count);
};
}
// FUNCTION: 0x00A6CA10
template<> ECBase::ECDynArray<std::wstring>::ECDynArray(std::wstring* first, unsigned int count)
{
    if (first != 0)
        assign(first, first + count);
}
