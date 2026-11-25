#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include <math.h>
#include <xmmintrin.h>
#include "ECBase/ECString.h"
#include "Math/Vector3f.h"
#include "Console/Console.h"

namespace Console {
void Print(const ECBase::ECString& text, int channel, float seconds);
}

namespace Physics {
// No PhysicsManager header yet (vftable 0x00B26A4C); the fields this function reads
class PhysicsManager {
public:
    void GetDebugRenderable(int index, unsigned int* count, Vector3f** vertices, unsigned int** colors);
private:
    int unk0[10];
    NxPhysicsSDK* physicsSdk;
    int unk2C[22];
    float debugValue;
    unsigned int unk88;
    Vector3f* unk8C;
    unsigned int* unk90;
    int unk94[3];
    __m128 debugRenderOrigin;
};
}

// FUNCTION: 0x00818F20
void Physics::PhysicsManager::GetDebugRenderable(int index, unsigned int* count, Vector3f** vertices, unsigned int** colors) {
    const NxDebugRenderable* data = physicsSdk->getScene(index)->getDebugRenderable();
    if (data == 0) {
        *count = 0;
        return;
    }
    *count = data->getNbLines();
    if (unk88 < *count) {
        delete[] unk8C;
        delete[] unk90;
        unk8C = new Vector3f[*count * 2];
        unk90 = new unsigned int[*count];
        unk88 = *count;
    }
    *vertices = unk8C;
    *colors = unk90;
    unsigned int selected = 0;
    const NxDebugLine* lines = data->getLines();
    for (unsigned int i = 0; i < *count; ++i) {
        const NxDebugLine& line = lines[i];
        if (debugValue == -1.0f ||
            (fabs(line.p0.x - debugRenderOrigin.m128_f32[0]) < debugValue &&
             fabs(line.p0.y - debugRenderOrigin.m128_f32[1]) < debugValue)) {
            unk8C[selected * 2].x = line.p0.x;
            unk8C[selected * 2].y = line.p0.y;
            unk8C[selected * 2].z = line.p0.z;
            Vector3f* outputX = unk8C;
            outputX[selected * 2 + 1].x = line.p1.x;
            Vector3f* outputY = unk8C;
            outputY[selected * 2 + 1].y = line.p1.y;
            Vector3f* outputZ = unk8C;
            outputZ[selected * 2 + 1].z = line.p1.z;
            unk90[selected++] = line.color;
        }
    }
    *count = selected;
    if (selected > 400000) {
        Console::Console::Get();
        Console::Print(L"Excessive amounts of physics trying to be rendered - game may become very slow.", 5, 10.0f);
        Console::Console::Get();
        Console::Print(L"The external physics visualization tool may be required.", 6, 10.0f);
        if (*count > 500000) {
            Console::Console::Get();
            Console::Print(L"Some physics geometry is skipped.", 7, 10.0f);
            *count = 500000;
        }
    }
}
