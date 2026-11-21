#include <vector>
#include <string>
#include <utility>
typedef std::pair<std::wstring, std::wstring> StringPair;
extern template __declspec(noinline) StringPair::pair();
extern template __declspec(noinline) std::vector<StringPair>::~vector();
extern template __declspec(noinline) void std::vector<StringPair>::resize(unsigned int, StringPair);
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
// FUNCTION: 0x005D8F60
ECDynArray<StringPair>::ECDynArray(unsigned int n) {
    if (n > 0) resize(n, StringPair());
}
}
