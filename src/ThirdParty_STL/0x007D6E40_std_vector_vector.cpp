#include <string>
#include <utility>
#include <vector>
namespace std { template<> pair<wstring, wstring>::pair(); }
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { std::pair<std::wstring, std::wstring> names; float f38, f3C; int unk40; };
}}}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n);
};
// FUNCTION: 0x007D6E40 ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::ECDynArray
template<class T> ECDynArray<T>::ECDynArray(unsigned int n) {
    if (n > 0) this->resize(n, T());
}
template class ECDynArray<EC::Cutscene::Actor::ClipRecord>;
}
