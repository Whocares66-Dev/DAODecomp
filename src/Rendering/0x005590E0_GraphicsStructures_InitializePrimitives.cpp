// Candidate for 0x005590E0 GraphicsStructures::InitializePrimitives.
namespace Graphics { class GraphicsDriver; }

#include "ResourceHandle.h"
#include "Math/VectorUA4f.h"

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    ResourceHandle handle;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class GraphicsStructures {
public:
    static Multithreading::SynchSafePointer<int> __cdecl CreateBoxMesh();
    static Multithreading::SynchSafePointer<int> __cdecl CreateConeMesh();
    static Multithreading::SynchSafePointer<int> __cdecl CreateCylinderMesh();
    static Multithreading::SynchSafePointer<int> __cdecl CreateCapsuleMesh();
    static Multithreading::SynchSafePointer<int> __cdecl CreateSphereMesh();
    static void __cdecl InitializePrimitives(Graphics::GraphicsDriver* device, int a, int segments);
};

extern Graphics::GraphicsDriver* g_primitiveGraphicsDriver;
extern int g_primitiveSegments;
extern ResourceHandle g_primitiveBoxMesh;
extern ResourceHandle g_primitiveConeMesh;
extern ResourceHandle g_primitiveCylinderMesh;
extern ResourceHandle g_primitiveCapsuleMesh;
extern ResourceHandle g_primitiveSphereMesh;
extern Math::VectorUA4f g_primitiveColor;
extern unsigned char g_primitiveMaterialText;
extern unsigned char g_primitiveMaterialNoD;
extern unsigned char g_primitiveMaterialW;
extern int DAT_00c31aa8;

// FUNCTION: 0x005590E0
void __cdecl GraphicsStructures::InitializePrimitives(Graphics::GraphicsDriver* device, int a, int segments)
{
    g_primitiveGraphicsDriver = device;
    g_primitiveSegments = segments;
    g_primitiveBoxMesh.operator=(GraphicsStructures::CreateBoxMesh().handle);
    g_primitiveConeMesh.operator=(GraphicsStructures::CreateConeMesh().handle);
    g_primitiveCylinderMesh.operator=(GraphicsStructures::CreateCylinderMesh().handle);
    g_primitiveCapsuleMesh.operator=(GraphicsStructures::CreateCapsuleMesh().handle);
    g_primitiveSphereMesh.operator=(GraphicsStructures::CreateSphereMesh().handle);

    __declspec(align(16)) float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;

    g_primitiveColor.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(v));
    g_primitiveMaterialText = 0;
    g_primitiveMaterialNoD = 1;
    g_primitiveMaterialW = 0;
    DAT_00c31aa8 = a;
}
