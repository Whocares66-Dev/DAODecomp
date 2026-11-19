#include <string.h>

namespace Renderer {
class GDynamicVertexStream {
public:
    int unk00;
    int unk04;
    int unk08;
    void* unk0C;
    void CopyIndexedTriangles(void* dest, int baseVertex, int stride, int firstIndex, int triangleCount);
};
}

// FUNCTION: 0x00A26810
void Renderer::GDynamicVertexStream::CopyIndexedTriangles(void* dest, int baseVertex, int stride, int firstIndex, int triangleCount)
{
    unsigned short* idx = (unsigned short*)((int)unk0C + firstIndex * 2);
    int base = baseVertex * stride + unk08;
    char* out = (char*)dest;
    switch (stride) {
    case 4:
        if (0 < triangleCount) {
            int* d = (int*)(out + 8);
            do {
                d[-2] = *(int*)(base + (unsigned)*idx * 4);
                d[-1] = *(int*)(base + (unsigned)idx[1] * 4);
                d[0] = *(int*)(base + (unsigned)idx[2] * 4);
                idx = idx + 3;
                d = d + 3;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    case 8:
        if (0 < triangleCount) {
            int* d = (int*)(out + 8);
            do {
                d[-2] = *(int*)(base + (unsigned)*idx * 8);
                d[-1] = *(int*)(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d[0] = *(int*)(base + (unsigned)*idx * 8);
                d[1] = *(int*)(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d[2] = *(int*)(base + (unsigned)*idx * 8);
                d[3] = *(int*)(base + 4 + (unsigned)*idx * 8);
                idx = idx + 1;
                d = d + 6;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    case 0xc:
        if (0 < triangleCount) {
            int* d = (int*)(out + 8);
            do {
                d[-2] = *(int*)(base + (unsigned)*idx * 0xc);
                d[-1] = *(int*)(base + 4 + (unsigned)*idx * 0xc);
                d[0] = *(int*)(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d[1] = *(int*)(base + (unsigned)*idx * 0xc);
                d[2] = *(int*)(base + 4 + (unsigned)*idx * 0xc);
                d[3] = *(int*)(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d[4] = *(int*)(base + (unsigned)*idx * 0xc);
                d[5] = *(int*)(base + 4 + (unsigned)*idx * 0xc);
                d[6] = *(int*)(base + 8 + (unsigned)*idx * 0xc);
                idx = idx + 1;
                d = d + 9;
                triangleCount = triangleCount - 1;
            } while (triangleCount != 0);
        }
        break;
    default:
        if (0 < triangleCount) {
            int count = triangleCount;
            do {
                memcpy(out, (void*)((unsigned)*idx * stride + base), stride);
                idx = idx + 1;
                memcpy(out, (void*)((unsigned)*idx * stride + base), stride);
                idx = idx + 1;
                memcpy(out, (void*)((unsigned)*idx * stride + base), stride);
                idx = idx + 1;
                out = out + stride * 3;
                count = count - 1;
            } while (count != 0);
        }
        break;
    }
}
