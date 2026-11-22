// Keep the STL convenience typedef separate from the legacy string declaration in Resources.h.
#define wstring VC8WString
#include <vector>
#undef wstring
#include "Resources.h"  // verified class header (tools/adopt.py)

inline Resources::~Resources() { Release(); }

template<> void std::vector<Resources>::resize(unsigned int, Resources);
template<> void std::vector<Resources>::_Tidy();

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}

// The empty-vector base and conditional resize follow the known ECDynArray count wrapper.
// FUNCTION: 0x00577F50
template<> ECBase::ECDynArray<Resources>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count, Resources());
}

