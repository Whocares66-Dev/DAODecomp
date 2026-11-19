namespace ECBase {
struct ECString { int unk0; };
template <class T>
struct ECDynArray {
    int unk0, unk4, unk8, unkC;
    void* operator=(void* other);
};
}

namespace CutscenePlayer {
struct Quaternion { float x, y, z, w; };
struct BindRecord {
    unsigned objectId;
    float position[3];
    float facing[3];
    float finalPos[3];
    Quaternion finalOri;
    bool putBack;
    ECBase::ECDynArray<ECBase::ECString> animationTreeNames;
    void* operator=(void* src);
};
}

// FUNCTION: 0x007D7100
void* CutscenePlayer::BindRecord::operator=(void* src)
{
    unsigned char* s = (unsigned char*)src;
    objectId = *(unsigned*)s;
    position[0] = *(float*)(s + 4);
    position[1] = *(float*)(s + 8);
    position[2] = *(float*)(s + 0xc);
    facing[0] = *(float*)(s + 0x10);
    facing[1] = *(float*)(s + 0x14);
    facing[2] = *(float*)(s + 0x18);
    finalPos[0] = *(float*)(s + 0x1c);
    finalPos[1] = *(float*)(s + 0x20);
    finalPos[2] = *(float*)(s + 0x24);
    finalOri.x = *(float*)(s + 0x28);
    finalOri.y = *(float*)(s + 0x2c);
    finalOri.z = *(float*)(s + 0x30);
    finalOri.w = *(float*)(s + 0x34);
    putBack = *(bool*)(s + 0x38);
    animationTreeNames.operator=(s + 0x3c);
    return this;
}
