#include <string>
#include <vector>

namespace ECBase {
template<class T>
class ECDynArray : public std::vector<T> {
public:
    explicit ECDynArray(unsigned int count = 0);
};
}

struct Quaternion {
    float x, y, z, w;
    Quaternion() : x(0.0f), y(0.0f), z(0.0f), w(1.0f) {}
};

class CutscenePlayer {
public:
    struct BindRecord {
        unsigned int objectId;
        float position[3];
        float facing[3];
        float finalPos[3];
        Quaternion finalOri;
        bool putBack;
        std::vector<std::wstring> animationTreeNames;
        BindRecord() : animationTreeNames(0) {}
    };
};

namespace ECBase {
// FUNCTION: 0x007E2660
template<>
ECDynArray<CutscenePlayer::BindRecord>::ECDynArray(unsigned int count)
{
    if (count > 0)
        resize(count);
}
}

