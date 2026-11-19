namespace Gff4 {
struct Block {
    int pad0[2];
    char* base;   // +0x08
};
// FUNCTION: 0x005FE6A0
void* CopyVector3(void* out, void* file, unsigned int offset) {
    float* src = (float*)(((Block*)file)->base + offset);
    float* dst = (float*)out;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    return out;
}
}
