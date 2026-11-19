// best attempt, score 4 (0 = match), Claude Haiku 5.5: Bytes match: 0 bytes differ, score 4 from one reference problem only. Shape: static stdcall CookConvexMesh(void* src, void* owner); builds 7-int desc on stack; cdecl call NxCookConvexMesh(&d, stream) (cdecl is what gives the add esp,0x24); `if (NxCookConvexMesh(&d, stream)) return true; return false;` (plain return or != 0 gives no test/setne or neg/sbb). NAME: 0x00ada308 nxcooking.dll!NxCookConvexMesh cannot be declared in C++ as the checker's namespace::class::member form (the name has a dot and is a DLL import); I declared it as a dllimport global function NxCookConvexMesh, which is the address-library name without the DLL prefix. Needs the keeper/checker to accept dll-import naming.
#include <windows.h>

__declspec(dllimport) char NxCookConvexMesh(const void* desc, void* stream);

namespace Physics {
class PhysicsManager {
public:
    static bool __stdcall CookConvexMesh(void* src, void* owner);
};
}

struct ConvexCookDesc {
    int f0;
    int f1;
    int f2;
    int f3;
    int f4;
    int f5;
    int f6;
};

// FUNCTION: 0x00819680
bool __stdcall Physics::PhysicsManager::CookConvexMesh(void* src, void* owner) {
    int* s = (int*)src;
    ConvexCookDesc d;
    d.f0 = s[0x38];
    d.f1 = s[0x39];
    d.f2 = s[0x3a];
    d.f3 = s[0x3b] * 3;
    d.f4 = s[0x3d];
    d.f5 = s[0x3e];
    d.f6 = s[0x3c];
    void* stream = (void*)((int*)owner)[1];
    if (NxCookConvexMesh(&d, stream)) return true;
    return false;
}
