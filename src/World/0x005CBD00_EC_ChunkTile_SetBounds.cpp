#include <xmmintrin.h>

namespace EC {

class CExteriorChunk;

class ChunkTile {
public:
    int pad0[161];                 // 0x000 .. 0x283
    void* unk284;                  // 0x284
    CExteriorChunk* unk288;        // 0x288
    int pad1[1];                   // 0x28C
    __m128 boundsSphere;           // 0x290
    float unk2A0;                  // 0x2A0
    float unk2A4;                  // 0x2A4
    float unk2A8;                  // 0x2A8
    float unk2AC;                  // 0x2AC
    float unk2B0;                  // 0x2B0
    float unk2B4;                  // 0x2B4
    int unk2B8;                    // 0x2B8
    int unk2BC;                    // 0x2BC

    void SetBounds(const void* sphere, float radius);
};

// FUNCTION: 0x005CBD00
void ChunkTile::SetBounds(const void* sphere, float radius) {
    __m128 s = *(const __m128*)sphere;
    _mm_store_ps((float*)&boundsSphere, s);
    unk2A0 = radius;
    unk2A4 = radius * radius;
    double mid = radius / 0.7770000100135803;
    if (mid < 80.0) {
        mid = 80.0;
    }
    unk2A8 = (float)mid;
    float t = (float)(radius / 0.5770000219345093);
    float v = (t > 15.0) ? 15.0f : t;
    unk2AC = v * v;
    double w = radius * 0.10000000149011612;
    if (10.0 < w) {
        w = 10.0;
    }
    unk2B0 = (float)w;
    double far = radius / 0.05240999907255173;
    double farD = (far < 160.0) ? 160.0 : far;
    unk2B4 = (float)farD;
}

}
