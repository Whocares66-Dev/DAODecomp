namespace Multithreading {
template<class T> class SynchSafePointer {
public:
 SynchSafePointer(void* object);
 ~SynchSafePointer() { Release(); }
 void Release();
private:
 void* target; bool weak;
};
}
class ResourceHandle : public Multithreading::SynchSafePointer<int> {
public:
 ResourceHandle(void* object) : Multithreading::SynchSafePointer<int>(object) {}
 ResourceHandle& operator=(const ResourceHandle& other);
};
__declspec(align(16)) struct Vec4 { float x,y,z,w; };
extern int g_primitiveSegments;
void operator_delete(void*);
class GraphicsStructures {
public:
 static ResourceHandle __cdecl CreatePrimitiveMesh(int, float*, int, unsigned short*, int);
 static void __cdecl BuildCircleVertices(const float*, float, int, float*);
 static ResourceHandle __cdecl CreateCylinderMesh();
};
#pragma optimize("y", off)
// FUNCTION: 0x00558D20
ResourceHandle __cdecl GraphicsStructures::CreateCylinderMesh()
{
 int vertexCount = g_primitiveSegments * 2 + 2;
 int indexCount = g_primitiveSegments * 4;
 float* vertices = new float[vertexCount * 3];
 unsigned short* indices = new unsigned short[indexCount * 3];
 indexCount *= 3;
 Vec4 centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
    GraphicsStructures::BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices);
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 1.0f;
    GraphicsStructures::BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices + g_primitiveSegments * 3);
    vertices[g_primitiveSegments * 6] = 0.0f;
    vertices[g_primitiveSegments * 6 + 1] = 0.0f;
    vertices[g_primitiveSegments * 6 + 2] = 0.0f;
    vertices[g_primitiveSegments * 6 + 3] = 0.0f;
    vertices[g_primitiveSegments * 6 + 4] = 0.0f;
    vertices[g_primitiveSegments * 6 + 5] = 1.0f;

    unsigned short i = 0;
    if (0 < g_primitiveSegments) {
        do {
            indices[i * 3] = i;
            indices[i * 3 + 1] = (unsigned short)(g_primitiveSegments * 2);
            indices[i * 3 + 2] = (unsigned short)((int)(i + 1) % g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 3] = (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 3 + 1] = (unsigned short)(g_primitiveSegments * 2 + 1);
            indices[(i + g_primitiveSegments) * 3 + 2] = (unsigned short)(i + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6] = (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6 + 1] = (unsigned short)(g_primitiveSegments + i);
            indices[(i + g_primitiveSegments) * 6 + 2] = i;
            indices[(i + g_primitiveSegments) * 6 + 3] = (unsigned short)((int)(i + 1) % g_primitiveSegments + g_primitiveSegments);
            indices[(i + g_primitiveSegments) * 6 + 4] = i;
            indices[(i + g_primitiveSegments) * 6 + 5] = (unsigned short)((int)(i + 1) % g_primitiveSegments);
            ++i;
        } while ((int)i < g_primitiveSegments);
    }
    ResourceHandle result(0);
    result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
    operator_delete(vertices);
    operator_delete(indices);
    return result;
}


