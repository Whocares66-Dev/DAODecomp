#include <vector>
#include <string>
#include <utility>
namespace std { template<> pair<wstring,wstring>::pair(); }
namespace EC { namespace Cutscene { namespace Actor {
struct ClipRecord { std::pair<std::wstring, std::wstring> names; int tail[3]; };
} } }
namespace std {
template<> void _Destroy_range(EC::Cutscene::Actor::ClipRecord*, EC::Cutscene::Actor::ClipRecord*, allocator<EC::Cutscene::Actor::ClipRecord>&, _Nonscalar_ptr_iterator_tag);
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    void Clear(bool release);
};
}
// FUNCTION: 0x007D7820
void ECBase::ECDynArray<EC::Cutscene::Actor::ClipRecord>::Clear(bool release)
{
    if (release) {
        this->clear();
        std::vector<EC::Cutscene::Actor::ClipRecord>().swap(*this);
    } else if (!this->empty()) {
        this->resize(0);
    }
}
