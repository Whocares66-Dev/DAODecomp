#include <string>
#include <vector>
#include "Quaternion.h"

namespace ECBase {
struct ECString;
template<class T> class ECDynArray;

// The string array occupies the four-word VC8 vector slot in BindRecord.
template<>
class ECDynArray<ECString> : public std::vector<std::wstring> {
public:
    explicit ECDynArray(unsigned int count) : std::vector<std::wstring>(count) {}
};
}

template<class Q>
__forceinline unsigned int InitializeOrientation(Q& target)
{
    const Quaternion identity(0, 0, 0, 1);
    target.x = identity.x;
    target.y = identity.y;
    target.z = identity.z;
    target.w = identity.w;
    return 0;
}

// BindRecord's header supplies its own quaternion with an explicit copy constructor.
#define Quaternion BindRecordQuaternion
// Supply the count constructor's default element initialization alongside the copy overload.
#define BindRecord(args) BindRecord() : animationTreeNames(InitializeOrientation(finalOri)) {} BindRecord(args)
#include "CutscenePlayer/BindRecord.h"
#undef BindRecord
#undef Quaternion

namespace ECBase {
template<>
class ECDynArray<CutscenePlayer::BindRecord> : public std::vector<CutscenePlayer::BindRecord> {
public:
    explicit ECDynArray(unsigned int count = 0);
};

// FUNCTION: 0x007E2660
ECDynArray<CutscenePlayer::BindRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}
}
