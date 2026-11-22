#include <xmmintrin.h>

namespace EC {

union __declspec(align(16)) V4 { struct { float x, y, z, w; }; __m128 m; };

__forceinline float Sq(float x) { return x * x; }
__forceinline float LenSq(V4& d) {
    return (d.y * d.y + d.x * d.x) + d.z * d.z;
}

class ChunkTile {
public:
    int pad0[164];
    V4 boundsSphere;               // 0x290
    float unk2A0;
    float radiusSq;                // 0x2A4
    float unk2A8;
    float unk2AC;
    float unk2B0;
    float unk2B4;
    int unk2B8;
    int unk2BC;
    int pad2[9];
    float distSq;                  // 0x2E4

    void SetDetail(int detailIndex, void* layout, bool flag);
    void ChooseDetail(void* pos, void* layout);
};

// FUNCTION: 0x005CCFE0
void ChunkTile::ChooseDetail(void* pos, void* layout) {
    V4 dv;
    __m128 bs = boundsSphere.m;
    dv.m = _mm_sub_ps(*(const __m128*)pos, bs);
    char* layoutBytes = (char*)layout;
    bool flag;
    float dist = LenSq(dv);
    unsigned int detailIndex = 1;
    distSq = dist;
    flag = true;
    if (!(radiusSq > dist)) {
        flag = false;
    }
    switch (unk2BC) {
    case -1:
        detailIndex = !(dist < unk2A8 * unk2A8);
        flag = true;
        break;
    case 0: {
        if (!(Sq(unk2B0 + unk2A8) < dist)) {
            detailIndex = 0;
        }
        break;
    }
    case 1: {
        if (dist < Sq(unk2A8 - unk2B0)) {
            detailIndex = 0;
            if (dist < unk2AC) {
                flag = true;
            }
        }
        break;
    }
    }
    if (*(char*)(layoutBytes + 0x580) != 0 && detailIndex == 1) {
        float* t = (float*)(layoutBytes + 0x570);
        V4 a;
        a.x = t[0]; a.y = t[1]; a.z = t[2];
        V4 d;
        d.m = _mm_sub_ps(bs, a.m);
        if (LenSq(d) < unk2A8 * unk2A8) {
            detailIndex = 0;
        }
    }
    if (*(char*)(layoutBytes + 0x581) != 0) {
        flag = false;
    }
    SetDetail((int)detailIndex, layout, flag);
}

}
