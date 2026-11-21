// Candidate for 0x005590E0 GraphicsStructures::InitializePrimitives.
namespace Graphics { class GraphicsDriver; }

namespace Multithreading {
template<class T> class SynchSafePointer {
public:
    T* target; bool weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

class ResourceHandle : public Multithreading::SynchSafePointer<int> {
public:
    ResourceHandle& operator=(const ResourceHandle& p);
};

namespace Math {
__declspec(align(16)) class VectorUA4f {
public:
    float x,y,z,w;
    VectorUA4f(const void* src) throw();
};
}

class GraphicsStructures {
public:
    static ResourceHandle __cdecl CreateBoxMesh();
    static ResourceHandle __cdecl CreateConeMesh();
    static ResourceHandle __cdecl CreateCylinderMesh();
    static ResourceHandle __cdecl CreateCapsuleMesh();
    static ResourceHandle __cdecl CreateSphereMesh();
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
    g_primitiveBoxMesh.operator=(GraphicsStructures::CreateBoxMesh());
    g_primitiveConeMesh.operator=(GraphicsStructures::CreateConeMesh());
    g_primitiveCylinderMesh.operator=(GraphicsStructures::CreateCylinderMesh());
    g_primitiveCapsuleMesh.operator=(GraphicsStructures::CreateCapsuleMesh());
    g_primitiveSphereMesh.operator=(GraphicsStructures::CreateSphereMesh());

    float v[4];
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[2] = 0.0f;
    v[3] = 1.0f;
    __declspec(align(16)) float tmp[4];
    g_primitiveColor.Math::VectorUA4f::VectorUA4f(&Math::VectorUA4f(v));
    g_primitiveMaterialText = 0;
    g_primitiveMaterialNoD = 1;
    g_primitiveMaterialW = 0;
    DAT_00c31aa8 = a;
}




