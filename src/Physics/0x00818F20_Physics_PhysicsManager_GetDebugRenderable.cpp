#ifndef WIN32
#define WIN32
#endif
#define NxMat34 DAO_unused_NxMat34
#include "NxMat34.h"
#undef NxMat34
#include <NxPhysics.h>
#include <math.h>
#include <xmmintrin.h>

namespace std {
class wstring {
    int pad[7];
public:
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace Console {
class Console {
public:
    static void* Get();
};
void Print(void* text, int channel, float seconds);
}

class Vector3 {
public:
    Vector3();
    float x, y, z, w;
};

namespace Physics {
class PhysicsManager {
public:
    void GetDebugRenderable(int index, unsigned int* count, Vector3** vertices, unsigned int** colors);
private:
    int unk0[10];
    NxPhysicsSDK* physicsSdk;
    int unk2C[22];
    float debugValue;
    unsigned int unk88;
    Vector3* unk8C;
    unsigned int* unk90;
    int unk94[3];
    __m128 debugRenderOrigin;
};
}

// FUNCTION: 0x00818F20
void Physics::PhysicsManager::GetDebugRenderable(int index, unsigned int* count, Vector3** vertices, unsigned int** colors) {
    const NxDebugRenderable* data = physicsSdk->getScene(index)->getDebugRenderable();
    if (data == 0) {
        *count = 0;
        return;
    }
    *count = data->getNbLines();
    if (unk88 < *count) {
        delete[] unk8C;
        delete[] unk90;
        unk8C = new Vector3[*count * 2];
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
            Vector3* outputX = unk8C;
            outputX[selected * 2 + 1].x = line.p1.x;
            Vector3* outputY = unk8C;
            outputY[selected * 2 + 1].y = line.p1.y;
            Vector3* outputZ = unk8C;
            outputZ[selected * 2 + 1].z = line.p1.z;
            unk90[selected++] = line.color;
        }
    }
    *count = selected;
    if (selected > 400000) {
        Console::Console::Get();
        {
            std::wstring s1(L"Excessive amounts of physics trying to be rendered - game may become very slow.");
            Console::Print(&s1, 5, 10.0f);
        }
        Console::Console::Get();
        {
            std::wstring s2(L"The external physics visualization tool may be required.");
            Console::Print(&s2, 6, 10.0f);
        }
        if (*count > 500000) {
            Console::Console::Get();
            {
                std::wstring s3(L"Some physics geometry is skipped.");
                Console::Print(&s3, 7, 10.0f);
            }
            *count = 500000;
        }
    }
}
