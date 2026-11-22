#include <string>
#include <vector>

template<> std::vector<std::wstring>::~vector();

namespace ECBase {
struct ECString;
template<class T> class ECDynArray;

// The animation names own a vector of wide strings.
template<> class ECDynArray<ECString> : public std::vector<std::wstring> {
public:
    ECDynArray(const ECDynArray& other);
    void* operator=(void* other);
};
}

#include "CutscenePlayer/BindRecord.h"

// FUNCTION: 0x007E0B50 std::vector<CutscenePlayer::BindRecord>::resize
template void std::vector<CutscenePlayer::BindRecord>::resize(size_type, CutscenePlayer::BindRecord);
