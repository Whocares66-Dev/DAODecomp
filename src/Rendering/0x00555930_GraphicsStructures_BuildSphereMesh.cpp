#include <math.h>
#include <xmmintrin.h>

struct SphereVec4;
class GraphicsStructures {
public:
    static void __cdecl BuildCircleVertices(const float* centre, float radius, int count, float* out);
    static void __cdecl BuildSphereMesh(const SphereVec4* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount);
};

void* __cdecl operator_new(unsigned int size);

__forceinline unsigned int SphereSizeOf(unsigned __int64 v)
{
    unsigned int hi = (unsigned int)(v >> 32);
    return (0u - (unsigned int)(hi != 0)) | (unsigned int)v;
}

__declspec(align(16)) struct SphereVec4 {
    float x, y, z, w;
};

struct SphereCount { int value; };
__forceinline SphereCount SphereDoubleCount(int n) { SphereCount c; c.value = n * 2; return c; }

// FUNCTION: 0x00555930
void __cdecl GraphicsStructures::BuildSphereMesh(const SphereVec4* centre, float radius, int slices, float** outVertices, int* outVertexCount, unsigned short** outIndices, int* outIndexCount)
{
    int rings = slices / 2;
    if (rings % 2 == 0)
        ++rings;

    int nv = rings * slices;
    int vertexCount = nv + 2;
    SphereCount triangleCount = SphereDoubleCount(nv);
    int indexCount = triangleCount.value * 3;
    *outIndexCount = indexCount;
    *outVertexCount = vertexCount;
    *(void**)outVertices = new float[vertexCount * 3];
    *(void**)outIndices = new unsigned short[indexCount];

    float step = (float)(3.1415927410125732 / (double)rings);
    int i = 0;
    if (0 < rings) {
        do {
            float angle = (float)i * step;
            float cs = (float)cos(angle);
            SphereVec4 offset;
            offset.x = 0.0f; offset.y = 0.0f; offset.z = cs * radius;
            SphereVec4 c;
            *(__m128*)&c = _mm_add_ps(*(__m128*)centre, *(__m128*)&offset);
            float sn = (float)sin(angle);
            GraphicsStructures::BuildCircleVertices((float*)&c, sn * radius, slices, *outVertices + i*slices*3);
            ++i;
        } while (i < rings);
    }

    float* p = (float*)((char*)*(void**)outVertices + nv * 0xc);
    float* cf = (float*)centre;
    p[0] = cf[0];
    p[1] = cf[1];
    p[2] = radius + cf[2];
    p[3] = cf[0];
    p[4] = cf[1];
    p[5] = cf[2] - radius;
    for (int i = 0; i < slices; ++i) {
        unsigned short current = (unsigned short)i;
        (*outIndices)[i*3] = current;
        int next = (i+1) % slices;
        (*outIndices)[i*3+1] = next;
        (*outIndices)[i*3+2] = slices*rings;
        for (int j = 0; j < rings-1; ++j) {
            (*outIndices)[slices*3 + j*slices*6 + i*6] = next+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+1] = current+(unsigned short)j*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+2] = current+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+3] = next+((unsigned short)j+1)*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+4] = next+(unsigned short)j*slices;
            (*outIndices)[slices*3 + j*slices*6 + i*6+5] = current+(unsigned short)j*slices;
        }
        (*outIndices)[(rings*2-1)*slices*3+i*3] = next+(rings-1)*slices;
        (*outIndices)[(unsigned int)((rings*2-1)*slices*3+i*3)+1] = current+(rings-1)*slices;
        (*outIndices)[(rings*2-1)*slices*3+i*3+2] = slices*rings+1;
    }
}
