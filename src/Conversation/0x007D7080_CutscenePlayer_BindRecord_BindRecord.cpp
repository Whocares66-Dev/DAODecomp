// Candidate for 0x007D7080 CutscenePlayer::BindRecord::BindRecord.

namespace ECBase {
struct ECString {
    int unk0;
};
template <class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    int unk0[4];
};
}

struct Vec3 {
    float x;
    float y;
    float z;
    Vec3() {}
    Vec3(const Vec3& o) { x = o.x; y = o.y; z = o.z; }
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    Quaternion() {}
    Quaternion(const Quaternion& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
};

namespace CutscenePlayer {
class BindRecord {
public:
    BindRecord(const BindRecord* src);

    unsigned int objectId;
    Vec3 position;
    Vec3 facing;
    Vec3 finalPos;
    Quaternion finalOri;
    bool putBack;
    ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
};
}

// FUNCTION: 0x007D7080
CutscenePlayer::BindRecord::BindRecord(const BindRecord* src)
    : objectId(src->objectId), position(src->position), facing(src->facing),
      finalPos(src->finalPos), finalOri(src->finalOri), putBack(src->putBack),
      animationTreeNames(src->animationTreeNames)
{
}
