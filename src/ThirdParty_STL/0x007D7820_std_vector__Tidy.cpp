#include <vector>
#include <string>
#define wstring ClipRecordWString
#include "EC/Cutscene/Actor/ClipRecord.h"  // verified class header (tools/adopt.py)
#undef wstring
namespace std { template<> pair<wstring,wstring>::pair(); }
struct DefaultClipRecord { std::pair<std::wstring, std::wstring> names; int tail[3]; DefaultClipRecord() {} };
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
        typedef EC::Cutscene::Actor::ClipRecord Record;
        typedef void (std::vector<Record>::*Resize)(unsigned int, DefaultClipRecord);
        Resize resize = reinterpret_cast<Resize>(static_cast<void (std::vector<Record>::*)(unsigned int, Record)>(&std::vector<Record>::resize));
        (this->*resize)(0, DefaultClipRecord());
    }
}
