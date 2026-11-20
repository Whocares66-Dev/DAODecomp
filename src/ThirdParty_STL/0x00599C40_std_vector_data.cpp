#include <vector>
#include <string>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    T* data();
};
}
// FUNCTION: 0x00599C40 ECBase::ECDynArray<std::basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t> > >::data
std::wstring* ECBase::ECDynArray<std::wstring>::data()
{
    if (!empty()) return &*begin();
    return 0;
}
