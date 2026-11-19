// Candidate for 0x008195C0 Physics::PhysicsManager::CookTriangleMesh.
#include <windows.h>

namespace Physics {
int __cdecl ToNxPlatform(int* platform);
}
__declspec(dllimport) char NxCookTriangleMesh(const void* desc, void* stream);

struct TriMeshDesc {
    int numVertices;
    int a4;
    int a8;
    int ac;
    int p10;
    int p14;
    int p18;
    int p1c;
    int p20;
    int p24;
    float f28;
    int p2c;
    float f30;
};

namespace Physics {
class PhysicsManager {
public:
    static bool __stdcall CookTriangleMesh(void* src, void* owner);
};
}

// FUNCTION: 0x008195C0
bool __stdcall Physics::PhysicsManager::CookTriangleMesh(void* src, void* owner) {
    TriMeshDesc d;
    d.p1c = 0;
    d.f28 = 0.0f;
    d.p20 = 0;
    d.p2c = 0;
    d.f30 = 0.001f;
    int* s = (int*)src;
    d.numVertices = s[0x38];
    d.a4 = s[0x39];
    d.a8 = s[0x3a];
    d.ac = s[0x3b] * 3;
    d.p10 = s[0x3d];
    d.p14 = s[0x3e];
    d.p24 = 0xff;
    d.p18 = s[0x3c];
    int platform = s[0x42];
    d.p24 = Physics::ToNxPlatform(&platform);
    d.f28 = *(float*)&s[0x41];
    void* stream = (void*)((int*)owner)[1];
    if (NxCookTriangleMesh(&d, stream)) return true;
    return false;
}
