namespace Gff4 {
float* CopyFloatVector3(float* __restrict dst, const void* base, int offset);
}

// FUNCTION: 0x00587F00
namespace Gff4 {
float* CopyFloatVector3(float* __restrict dst, const void* base, int offset) {
    const char* b = (const char*)base;
    dst[0] = *(const float*)(b + offset);
    dst[1] = *(const float*)(b + offset + 4);
    dst[2] = *(const float*)(b + offset + 8);
    return dst;
}
}
