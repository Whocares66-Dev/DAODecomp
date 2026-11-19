// Candidate for 0x00527ED0 Eclipse::IGraphicsInternal::CreateDebugMesh. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
void * __cdecl CreateTriangleMeshPrimitive(int primitiveType, void * points, void * colours, int physics);
}

namespace Eclipse {
class IGraphicsInternal {
public:
    void * CreateDebugMesh(void * points);
};
}

// FUNCTION: 0x00527ED0
void * Eclipse::IGraphicsInternal::CreateDebugMesh(void * points)
{
    return GraphicsStructures::CreateTriangleMeshPrimitive(4, points, 0, 0);
}
