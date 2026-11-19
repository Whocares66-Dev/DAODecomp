#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class ChunkManager {
public:
    char pad0[0x550];
    Vec4f streamPoint;
    char pad1[0x570 - 0x560];
    Vec4f field570;
};

class CCArea {
public:
    char pad0[0x658];
    ChunkManager* chunkManager;
};

class CutscenePlayer {
public:
    CCArea* area;
    char pad0[8 - 4];
    float runTime;

    float* SampleLodPosition(float* out, float time);
    void UpdateLodPositions(float t);
};

// FUNCTION: 0x007D3A10
void CutscenePlayer::UpdateLodPositions(float t)
{
    if (area != 0) {
        ChunkManager* cm = area->chunkManager;
        if (cm != 0) {
            Vec4f p;
            SampleLodPosition((float*)&p, t);
            *(__m128*)&cm->streamPoint = *(__m128*)&p;
            double time = t + 1.0;
            if (!(runTime > time)) {
                time = runTime;
            }
            SampleLodPosition((float*)&p, (float)time);
            *(__m128*)&cm->field570 = *(__m128*)&p;
        }
    }
}
