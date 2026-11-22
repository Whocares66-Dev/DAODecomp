#define wstring VC8WideString
#include <vector>
#undef wstring
// The shared declaration omits the default constructor used by resize.
#define i40 i40; ClipRecord()
#include "EC/Cutscene/Actor/ClipRecord.h"
#undef i40

EC::Cutscene::Actor::ClipRecord::ClipRecord() {}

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
