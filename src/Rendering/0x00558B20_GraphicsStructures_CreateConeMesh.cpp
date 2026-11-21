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
 static ResourceHandle __cdecl CreateConeMesh();
};
#pragma optimize("y", off)
// FUNCTION: 0x00558B20
ResourceHandle __cdecl GraphicsStructures::CreateConeMesh()
{
 int vertexCount = g_primitiveSegments + 2;
 int indexCount = g_primitiveSegments * 2;
 float* vertices = new float[vertexCount * 3];
 unsigned short* indices = new unsigned short[indexCount * 3];
 indexCount *= 3;
 Vec4 centre;
 centre.x = 0.0f; centre.y = 0.0f; centre.z = 0.0f;
 BuildCircleVertices(&centre.x, 1.0f, g_primitiveSegments, vertices);
 vertices[g_primitiveSegments * 3] = 0.0f;
 vertices[g_primitiveSegments * 3 + 1] = 0.0f;
 vertices[g_primitiveSegments * 3 + 2] = 0.0f;
 vertices[g_primitiveSegments * 3 + 3] = 0.0f;
 vertices[g_primitiveSegments * 3 + 4] = 0.0f;
 vertices[g_primitiveSegments * 3 + 5] = 1.0f;
 unsigned short i = 0;

 if (g_primitiveSegments > 0) do {
  int next = i + 1;
  unsigned short* p = indices + i * 3;
  p[0] = (unsigned short)(next % g_primitiveSegments);
  p[1] = (unsigned short)i;
  p[2] = (unsigned short)g_primitiveSegments;
  indices[(g_primitiveSegments + i) * 3] = (unsigned short)i;
  indices[(g_primitiveSegments + i) * 3 + 1] = (unsigned short)((i + 1) % g_primitiveSegments);
  indices[(g_primitiveSegments + i) * 3 + 2] = (unsigned short)(g_primitiveSegments + 1);
  ++i;

 } while (i < g_primitiveSegments);
 ResourceHandle result(0);
 result = CreatePrimitiveMesh(0, vertices, vertexCount, indices, indexCount);
 operator_delete(vertices);
 operator_delete(indices);
 return result;
}




